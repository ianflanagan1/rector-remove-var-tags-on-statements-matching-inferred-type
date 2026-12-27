<?php

declare(strict_types=1);

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType;

use PhpParser\Node\Expr;
use PhpParser\Node\Expr\ArrayDimFetch;
use PhpParser\Node\Expr\Assign;
use PhpParser\Node\Expr\AssignRef;
use PhpParser\Node\Expr\List_;
use PhpParser\Node\Expr\Variable;
use PhpParser\Node\StaticVar;
use PhpParser\Node\Stmt;
use PhpParser\Node\Stmt\Expression;
use PhpParser\Node\Stmt\Foreach_;
use PhpParser\Node\Stmt\Global_;
use PhpParser\Node\Stmt\Return_;
use PhpParser\Node\Stmt\Static_;
use PHPStan\Analyser\Scope;
use PHPStan\PhpDocParser\Ast\PhpDoc\PhpDocChildNode;
use PHPStan\PhpDocParser\Ast\PhpDoc\PhpDocTagNode;
use PHPStan\Type\FileTypeMapper;
use PHPStan\Type\Type;
use Rector\NodeTypeResolver\DependencyInjection\PHPStanServicesFactory;
use Rector\PhpParser\Node\FileNode;
use Rector\PHPStan\ScopeFetcher;

/**
 * Decides whether a statement's var tags for one variable, or its tags without a variable name,
 * can go: each tag's type equals the type PHPStan infers for the target without them, and
 * removing them widens no type PHPStan gives the target in or after the statement.
 */
final readonly class RedundantTagFinder
{
    private FileTypeMapper $fileTypeMapper;

    public function __construct(
        private Reanalyser $reanalyser,
        PHPStanServicesFactory $phpStanServicesFactory,
    ) {
        $this->fileTypeMapper = $phpStanServicesFactory->getByType(FileTypeMapper::class);
    }

    /**
     * @param array<PhpDocChildNode> $docblock the statement's docblock
     * @param list<PhpDocTagNode> $tags its var tags for one variable, or those without a variable name
     * @param string $variableName the variable the tags name, with its $, or '' for none
     */
    public function areRedundant(
        FileNode $file,
        Expression|Return_|Foreach_|Static_|Global_ $statement,
        array $docblock,
        array $tags,
        string $variableName,
        string $filePath,
    ): bool {
        $target = $this->target($statement, $variableName);
        if (! $target instanceof Target) {
            return false;
        }

        $tagTypes = [];
        foreach ($tags as $tag) {
            $tagType = $this->tagType(ScopeFetcher::fetch($statement), $tag);
            if (! $tagType instanceof Type) {
                return false;
            }

            $tagTypes[] = $tagType;
        }

        [$withTags, $withoutTags] = $this->reanalyser->scopesAt(
            $file,
            $statement,
            array_filter($docblock, static fn (PhpDocChildNode $child): bool => ! in_array($child, $tags, true)),
            $target->points,
            $filePath,
        );

        foreach ($target->points as $index => $point) {
            $typeWithTags = $withTags[$index]->getType($target->expression);
            $typeWithoutTags = $withoutTags[$index]->getType($target->expression);
            // without the tags PHPStan may know more, as where a tag on a foreach loop's array
            // keeps PHPStan from knowing that the array isn't empty inside it, but never less
            if (! $typeWithTags->isSuperTypeOf($typeWithoutTags)->yes()) {
                return false;
            }

            if ($point === $target->mainPoint && ! self::allEqual($tagTypes, $typeWithoutTags)) {
                return false;
            }
        }

        return true;
    }

    /**
     * @param list<Type> $types
     */
    private static function allEqual(array $types, Type $type): bool
    {
        foreach ($types as $each) {
            if (! $each->equals($type)) {
                return false;
            }
        }

        return true;
    }

    /**
     * What the tags give a type to, as PHPStan applies them: NodeScopeResolver and the statement
     * handlers it calls, and the VarAnnotationProcessor they share
     */
    private function target(Expression|Return_|Foreach_|Static_|Global_ $statement, string $variableName): ?Target
    {
        if ($variableName === '') {
            if ($statement instanceof Return_) {
                return $statement->expr === null ? null : Target::returnedExpression($statement->expr);
            }

            // above a foreach loop over a variable, PHPStan gives the tag's type to that variable too
            if ($statement instanceof Foreach_) {
                return null;
            }

            $assignedVariables = $this->assignedVariables($statement);

            return count($assignedVariables) === 1 ? self::variableTarget($statement, $assignedVariables[0], Point::AfterStatement) : null;
        }

        $name = substr($variableName, 1);
        if ($statement instanceof Foreach_) {
            if (in_array($name, $this->assignedVariables($statement), true)) {
                return self::variableTarget($statement, $name, Point::StartOfLoopBody);
            }

            return $statement->expr instanceof Variable && $statement->expr->name === $name ? self::variableTarget($statement, $name, Point::Statement) : null;
        }

        if (in_array($name, $this->assignedVariables($statement), true)) {
            return self::variableTarget($statement, $name, Point::AfterStatement);
        }

        // a tag for a variable it doesn't declare does nothing on these
        if ($statement instanceof Static_ || $statement instanceof Global_) {
            return null;
        }

        // the tag gives an existing variable its type before the statement runs
        return self::variableTarget($statement, $name, Point::Statement);
    }

    /**
     * The variables the statement assigns, which a tag gives its type to after the statement
     * assigns them (for a foreach loop, at the start of each pass of its body)
     *
     * @return list<string>
     */
    private function assignedVariables(Stmt $statement): array
    {
        $assigned = match (true) {
            $statement instanceof Expression => $statement->expr instanceof Assign || $statement->expr instanceof AssignRef ? [$statement->expr->var] : [],
            $statement instanceof Foreach_ => [$statement->valueVar, ...($statement->keyVar === null ? [] : [$statement->keyVar])],
            $statement instanceof Static_ => array_map(static fn (StaticVar $staticVar): Variable => $staticVar->var, $statement->vars),
            $statement instanceof Global_ => $statement->vars,
            default => [],
        };

        $names = [];
        foreach ($assigned as $expr) {
            $names = [...$names, ...self::variablesAssignedBy($expr)];
        }

        return $names;
    }

    /**
     * The variables an assignment to the expression assigns, as PHPStan's
     * NodeScopeResolver::getAssignedVariables() finds them: a variable, the variables a list
     * destructures into, and the variable an array element belongs to
     *
     * @return list<string>
     */
    private static function variablesAssignedBy(Expr $expr): array
    {
        if ($expr instanceof Variable) {
            return is_string($expr->name) ? [$expr->name] : [];
        }

        if ($expr instanceof List_) {
            $names = [];
            foreach ($expr->items as $item) {
                $names = [...$names, ...($item === null ? [] : self::variablesAssignedBy($item->value))];
            }

            return $names;
        }

        return $expr instanceof ArrayDimFetch ? self::variablesAssignedBy($expr->var) : [];
    }

    /**
     * A variable's points: the statement, where PHPStan gives a tag's type to an existing
     * variable; just after it, unless it returns; and the start of a foreach loop's body
     */
    private static function variableTarget(Expression|Return_|Foreach_|Static_|Global_ $statement, string $name, Point $mainPoint): Target
    {
        $points = [
            Point::Statement,
            ...($statement instanceof Return_ ? [] : [Point::AfterStatement]),
            ...($statement instanceof Foreach_ ? [Point::StartOfLoopBody] : []),
        ];

        return Target::variable($name, $points, $mainPoint);
    }

    /**
     * The tag's type as PHPStan resolves it on this statement
     */
    private function tagType(Scope $scope, PhpDocTagNode $tag): ?Type
    {
        $varTags = $this->fileTypeMapper->getResolvedPhpDoc(
            $scope->getFile(),
            $scope->getClassReflection()?->getName(),
            $scope->getTraitReflection()?->getName(),
            $scope->getFunction()?->getName(),
            "/** {$tag} */",
        )->getVarTags();

        return count($varTags) === 1 ? array_values($varTags)[0]->getType() : null;
    }
}
