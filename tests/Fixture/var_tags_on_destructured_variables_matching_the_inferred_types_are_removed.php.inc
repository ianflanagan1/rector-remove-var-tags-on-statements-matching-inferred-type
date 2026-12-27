<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\Destructuring;

/**
 * @return array{int, string}
 */
function pair(): array
{
    return [1, 'a'];
}

function run(): void
{
    /**
     * @var int $id
     * @var string $name
     */
    [$id, $name] = pair();
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\Destructuring;

/**
 * @return array{int, string}
 */
function pair(): array
{
    return [1, 'a'];
}

function run(): void
{
    [$id, $name] = pair();
}

?>
