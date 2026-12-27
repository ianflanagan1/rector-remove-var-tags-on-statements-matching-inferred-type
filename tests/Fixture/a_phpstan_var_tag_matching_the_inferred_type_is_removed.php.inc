<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\SpellingPhpstan;

final class Order
{
}

function order(): Order
{
    return new Order();
}

function run(): void
{
    /** @phpstan-var Order $order */
    $order = order();
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\SpellingPhpstan;

final class Order
{
}

function order(): Order
{
    return new Order();
}

function run(): void
{
    $order = order();
}

?>
