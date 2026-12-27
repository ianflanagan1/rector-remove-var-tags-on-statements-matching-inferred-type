<?php

declare(strict_types=1);

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType;

use Override;
use PhpParser\Comment\Doc;
use PhpParser\Node;
use PhpParser\Node\Stmt\Expression;
use PhpParser\Node\Stmt\Foreach_;
use PhpParser\Node\Stmt\Global_;
use PhpParser\Node\Stmt\Return_;
use PhpParser\Node\Stmt\Static_;
use PHPStan\PhpDocParser\Ast\PhpDoc\PhpDocTagNode;
use PHPStan\PhpDocParser\Ast\PhpDoc\VarTagValueNode;
use Rector\BetterPhpDocParser\PhpDocInfo\PhpDocInfoFactory;
use Rector\Comments\NodeDocBlock\DocBlockUpdater;
use Rector\PhpParser\Node\FileNode;
use Rector\Rector\AbstractRector;
use Rector\RuleDoc\CodeSample\CodeSample;
use Rector\RuleDoc\Contract\DocumentedRuleInterface;
use Rector\RuleDoc\RuleDefinition;

/**
 * Removes a var tag (@var, @phan-var, @psalm-var or @phpstan-var) on a statement when its type
 * equals the type PHPStan infers for its target without it. RedundantTagFinder makes that
 * decision; this rule finds the statements and removes the tags.
 */
final class RemoveVarTagsOnStatementsMatchingInferredTypeRector extends AbstractRector implements DocumentedRuleInterface
{
    /**
     * The tags PHPStan reads as a var tag, as its PhpDocNodeResolver::resolveVarTags() lists them
     */
    private const array VAR_TAG_NAMES = ['@var', '@phan-var', '@psalm-var', '@phpstan-var'];

    public function __construct(
        private readonly PhpDocInfoFactory $phpDocInfoFactory,
        private readonly DocBlockUpdater $docBlockUpdater,
        private readonly RedundantTagFinder $redundantTagFinder,
    ) {
    }

    #[Override]
    public function getRuleDefinition(): RuleDefinition
    {
        return new RuleDefinition('Remove a @var tag on a statement when its type equals the type PHPStan infers without it', [
            new CodeSample(
                <<<'CODE_SAMPLE'
                    function total(): int
                    {
                        return 1;
                    }

                    /** @var int $total */
                    $total = total();
                    CODE_SAMPLE,
                <<<'CODE_SAMPLE'
                    function total(): int
                    {
                        return 1;
                    }

                    $total = total();
                    CODE_SAMPLE,
            ),
        ]);
    }

    /**
     * @return array<class-string<Node>>
     */
    #[Override]
    public function getNodeTypes(): array
    {
        // each decision has PHPStan analyse a copy of the whole file, so the rule works on files
        return [FileNode::class];
    }

    /**
     * @param FileNode $node
     */
    #[Override]
    public function refactor(Node $node): ?Node
    {
        $changed = false;
        foreach ($this->statements($node) as $statement) {
            if ($this->removeRedundantTags($node, $statement)) {
                $changed = true;
            }
        }

        return $changed ? $node : null;
    }

    /**
     * The statements in the file that a var tag can be on
     *
     * @return list<Expression|Return_|Foreach_|Static_|Global_>
     */
    private function statements(FileNode $file): array
    {
        $statements = [];
        $this->traverseNodesWithCallable($file->stmts, static function (Node $node) use (&$statements): null {
            if ($node instanceof Expression || $node instanceof Return_ || $node instanceof Foreach_ || $node instanceof Static_ || $node instanceof Global_) {
                $statements[] = $node;
            }

            return null;
        });

        return $statements;
    }

    private function removeRedundantTags(FileNode $file, Expression|Return_|Foreach_|Static_|Global_ $statement): bool
    {
        // PHPStan reads every docblock above a statement, Rector only the last
        if (count(array_filter($statement->getComments(), static fn (object $comment): bool => $comment instanceof Doc)) !== 1) {
            return false;
        }

        $phpDocNode = $this->phpDocInfoFactory->createFromNodeOrEmpty($statement)->getPhpDocNode();

        $varTags = [];
        foreach ($phpDocNode->children as $child) {
            if ($child instanceof PhpDocTagNode && $child->value instanceof VarTagValueNode && in_array($child->name, self::VAR_TAG_NAMES, true)) {
                $varTags[] = ['variableName' => $child->value->variableName, 'tag' => $child];
            }
        }

        $variableNames = array_unique(array_column($varTags, 'variableName'));
        $changed = false;
        foreach ($variableNames as $variableName) {
            // PHPStan reads only the tags without a variable name when there are any, so removing
            // them would bring the named ones into effect
            if ($variableName === '' && count($variableNames) > 1) {
                continue;
            }

            $tags = [];
            foreach ($varTags as $varTag) {
                if ($varTag['variableName'] === $variableName) {
                    $tags[] = $varTag['tag'];
                }
            }

            if (! $this->redundantTagFinder->areRedundant($file, $statement, $phpDocNode->children, $tags, $variableName, $this->getFile()->getFilePath())) {
                continue;
            }

            $phpDocNode->children = array_filter($phpDocNode->children, static fn (object $child): bool => ! in_array($child, $tags, true));
            $this->docBlockUpdater->updateRefactoredNodeWithPhpDocInfo($statement);
            $changed = true;
        }

        return $changed;
    }
}
