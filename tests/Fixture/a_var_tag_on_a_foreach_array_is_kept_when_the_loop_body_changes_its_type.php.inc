<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ForeachArrayRetyped;

/**
 * @param list<int> $ids
 */
function run(array $ids): void
{
    /** @var list<int> $ids */
    foreach ($ids as $id) {
        $ids = 'none';
    }
}

?>
