<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ForeachIterated;

/**
 * @param list<int> $ids
 */
function run(array $ids): void
{
    /** @var list<int> $ids */
    foreach ($ids as $id) {
        echo $id;
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ForeachIterated;

/**
 * @param list<int> $ids
 */
function run(array $ids): void
{
    foreach ($ids as $id) {
        echo $id;
    }
}

?>
