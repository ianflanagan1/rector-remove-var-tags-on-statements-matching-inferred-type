<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\Wider;

/**
 * @return list<int>
 */
function ids(): array
{
    return [];
}

function run(): void
{
    /** @var array<int> $ids */
    $ids = ids();
}

?>
