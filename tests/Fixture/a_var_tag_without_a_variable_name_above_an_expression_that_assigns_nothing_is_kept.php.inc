<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ExpressionUnnamed;

function run(int $id): void
{
    /** @var int */
    strlen((string) $id);
}

?>
