<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\DestructuringNested;

/**
 * @return array{array{int}}
 */
function nested(): array
{
    return [[1]];
}

function run(): void
{
    /** @var int $id */
    [[$id]] = nested();
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\DestructuringNested;

/**
 * @return array{array{int}}
 */
function nested(): array
{
    return [[1]];
}

function run(): void
{
    [[$id]] = nested();
}

?>
