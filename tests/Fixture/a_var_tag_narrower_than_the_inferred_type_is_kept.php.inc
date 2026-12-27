<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\Narrower;

/**
 * @return list<int|string>
 */
function ids(): array
{
    return [];
}

function run(): void
{
    /** @var list<int> $ids */
    $ids = ids();
}

?>
