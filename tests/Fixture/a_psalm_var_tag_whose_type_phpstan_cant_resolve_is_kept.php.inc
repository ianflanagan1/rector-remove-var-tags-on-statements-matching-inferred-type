<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\PsalmUnresolvable;

function run(): void
{
    /** @psalm-var array<int, int, int> $ids */
    $ids = [];
}

?>
