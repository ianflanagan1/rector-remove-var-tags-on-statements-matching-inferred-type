<?php

declare(strict_types=1);

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType;

use Override;
use PhpParser\Node;
use PhpParser\NodeVisitor;
use PhpParser\NodeVisitorAbstract;

/**
 * Takes the probe statements out of whatever lists of statements hold them
 */
final class ProbeRemover extends NodeVisitorAbstract
{
    /**
     * @param array<Node> $probes
     */
    public function __construct(
        private readonly array $probes,
    ) {
    }

    #[Override]
    public function leaveNode(Node $node): ?int
    {
        return in_array($node, $this->probes, true) ? NodeVisitor::REMOVE_NODE : null;
    }
}
