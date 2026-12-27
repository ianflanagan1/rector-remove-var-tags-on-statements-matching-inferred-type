<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ForeachValueWithKey;

/**
 * @param array<string, int> $totals
 */
function run(array $totals): void
{
    /** @var int $total */
    foreach ($totals as $name => $total) {
        echo $total;
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ForeachValueWithKey;

/**
 * @param array<string, int> $totals
 */
function run(array $totals): void
{
    foreach ($totals as $name => $total) {
        echo $total;
    }
}

?>
