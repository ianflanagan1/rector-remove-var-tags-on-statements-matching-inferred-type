<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\GlobalNarrowing;

function run(): void
{
    /** @var array<string, string> $config */
    global $config;
}

?>
