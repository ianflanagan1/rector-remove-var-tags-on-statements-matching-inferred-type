<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ForeachKey;

/**
 * @param array<string, int> $totals
 */
function run(array $totals): void
{
    /** @var string $name */
    foreach ($totals as $name => $total) {
        echo $name;
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ForeachKey;

/**
 * @param array<string, int> $totals
 */
function run(array $totals): void
{
    foreach ($totals as $name => $total) {
        echo $name;
    }
}

?>
