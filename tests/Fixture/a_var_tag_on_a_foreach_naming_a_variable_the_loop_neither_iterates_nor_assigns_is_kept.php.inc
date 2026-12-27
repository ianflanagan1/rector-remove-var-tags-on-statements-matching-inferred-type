<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ForeachOther;

/**
 * @param list<int> $ids
 */
function run(array $ids, int $total): void
{
    /** @var int $total */
    foreach ($ids as $id) {
        echo $id;
    }
}

?>
