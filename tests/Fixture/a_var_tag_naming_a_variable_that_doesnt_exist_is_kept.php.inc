<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\Undefined;

function run(): void
{
    /** @var int $missing */
    strlen('a');
}

?>
