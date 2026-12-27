<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ArrayElement;

function run(): void
{
    /** @var array{1} $ids */
    $ids[] = 1;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ArrayElement;

function run(): void
{
    $ids[] = 1;
}

?>
