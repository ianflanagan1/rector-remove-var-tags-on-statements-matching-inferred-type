<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ForeachArrayChanged;

/**
 * @param list<int> $ids
 */
function run(array $ids): void
{
    /** @var int $id */
    foreach ($ids as $id) {
        $ids[] = 'next';
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ForeachArrayChanged;

/**
 * @param list<int> $ids
 */
function run(array $ids): void
{
    foreach ($ids as $id) {
        $ids[] = 'next';
    }
}

?>
