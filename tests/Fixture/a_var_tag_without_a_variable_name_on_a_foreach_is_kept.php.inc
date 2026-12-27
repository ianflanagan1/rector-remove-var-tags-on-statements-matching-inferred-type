<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ForeachUnnamed;

/**
 * @param list<int> $ids
 */
function run(array $ids): void
{
    /** @var int */
    foreach ($ids as $id) {
        echo $id;
    }
}

?>
