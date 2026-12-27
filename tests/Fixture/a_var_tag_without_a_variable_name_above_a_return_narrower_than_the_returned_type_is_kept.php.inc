<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ReturnUnnamedNarrower;

function id(): int|string
{
    return 1;
}

function run(): int
{
    /** @var int */
    return id();
}

?>
