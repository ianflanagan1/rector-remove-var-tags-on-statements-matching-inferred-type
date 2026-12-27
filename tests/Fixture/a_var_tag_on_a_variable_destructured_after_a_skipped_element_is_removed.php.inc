<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\DestructuringHole;

/**
 * @return array{int, string}
 */
function pair(): array
{
    return [1, 'a'];
}

function run(): void
{
    /** @var string $name */
    [, $name] = pair();
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\DestructuringHole;

/**
 * @return array{int, string}
 */
function pair(): array
{
    return [1, 'a'];
}

function run(): void
{
    [, $name] = pair();
}

?>
