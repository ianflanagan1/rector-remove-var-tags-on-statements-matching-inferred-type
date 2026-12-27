<?php

declare(strict_types=1);

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType;

use PhpParser\Comment\Doc;
use PhpParser\Node\Expr\ConstFetch;
use PhpParser\Node\Name;
use PhpParser\Node\Stmt;
use PhpParser\Node\Stmt\Expression;
use PhpParser\Node\Stmt\Foreach_;
use PhpParser\NodeTraverser;
use PHPStan\Analyser\Scope;
use PHPStan\PhpDocParser\Ast\PhpDoc\PhpDocChildNode;
use PHPStan\PhpDocParser\Ast\PhpDoc\PhpDocNode;
use Rector\NodeTypeResolver\Node\AttributeKey;
use Rector\NodeTypeResolver\PHPStan\Scope\PHPStanNodeScopeResolver;
use Rector\PhpParser\Node\FileNode;
use Rector\PHPStan\ScopeFetcher;

/**
 * Has PHPStan analyse the file with a statement's docblock replaced, then again as it is, and
 * reads the scope it gives each point each time. A point after the statement or at the start of
 * its loop body gets a probe there, a statement that changes nothing, for both analyses.
 */
final readonly class Reanalyser
{
    public function __construct(
        private PHPStanNodeScopeResolver $phpStanNodeScopeResolver,
    ) {
    }

    /**
     * The scope PHPStan gives each point, in the order of the points: with the docblock as it
     * is, then with the docblock replaced
     *
     * @param array<PhpDocChildNode> $replacedDocblock
     * @param list<Point> $points
     * @return array{list<Scope>, list<Scope>}
     */
    public function scopesAt(FileNode $file, Stmt $statement, array $replacedDocblock, array $points, string $filePath): array
    {
        $nodes = [];
        foreach ($points as $point) {
            $nodes[] = self::nodeAt($point, $file, $statement);
        }

        $comments = $statement->getComments();
        $replacedComments = array_filter($comments, static fn (object $comment): bool => ! $comment instanceof Doc);
        if ($replacedDocblock !== []) {
            $replacedComments[] = new Doc((string) new PhpDocNode($replacedDocblock));
        }

        $statement->setAttribute(AttributeKey::COMMENTS, $replacedComments);
        $scopesWithReplacedDocblock = $this->analyse($file, $nodes, $filePath);

        // analysed last, so the file keeps the scopes PHPStan gives it as it is
        $statement->setAttribute(AttributeKey::COMMENTS, $comments);
        $scopes = $this->analyse($file, $nodes, $filePath);

        $remover = new NodeTraverser(new ProbeRemover(array_filter($nodes, static fn (Stmt $node): bool => $node !== $statement)));
        $remover->traverse([$file]);

        return [$scopes, $scopesWithReplacedDocblock];
    }

    /**
     * @param list<Stmt> $nodes
     * @return list<Scope>
     */
    private function analyse(FileNode $file, array $nodes, string $filePath): array
    {
        $this->phpStanNodeScopeResolver->processNodes([$file], $filePath);

        return array_map(ScopeFetcher::fetch(...), $nodes);
    }

    private static function nodeAt(Point $point, FileNode $file, Stmt $statement): Stmt
    {
        // a probe changes nothing, so the scope it gets is the one at its place
        return match ($point) {
            Point::Statement => $statement,
            Point::AfterStatement => self::putAfter(self::probe(), $statement, $file),
            Point::StartOfLoopBody => self::putAtStartOfLoopBody(self::probe(), $statement),
        };
    }

    private static function probe(): Stmt
    {
        return new Expression(new ConstFetch(new Name('null')));
    }

    private static function putAfter(Stmt $probe, Stmt $statement, FileNode $file): Stmt
    {
        $appender = new NodeTraverser(new ProbeAppender($statement, $probe));
        $appender->traverse([$file]);

        return $probe;
    }

    private static function putAtStartOfLoopBody(Stmt $probe, Stmt $statement): Stmt
    {
        if ($statement instanceof Foreach_) {
            $statement->stmts = [$probe, ...$statement->stmts];
        }

        return $probe;
    }
}
