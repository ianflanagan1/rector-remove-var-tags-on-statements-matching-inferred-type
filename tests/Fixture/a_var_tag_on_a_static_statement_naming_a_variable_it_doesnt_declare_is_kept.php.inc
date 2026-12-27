<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\StaticOther;

function run(int $id): void
{
    /** @var int $id */
    static $count = 0;
}

?>
