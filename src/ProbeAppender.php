<?php

declare(strict_types=1);

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType;

use Override;
use PhpParser\Node;
use PhpParser\Node\Stmt;
use PhpParser\NodeVisitorAbstract;

/**
 * Puts a probe statement just after a statement, in whatever list of statements holds it
 */
final class ProbeAppender extends NodeVisitorAbstract
{
    public function __construct(
        private readonly Stmt $statement,
        private readonly Stmt $probe,
    ) {
    }

    /**
     * @return list<Stmt>|null
     */
    #[Override]
    public function leaveNode(Node $node): ?array
    {
        return $node === $this->statement ? [$this->statement, $this->probe] : null;
    }
}
