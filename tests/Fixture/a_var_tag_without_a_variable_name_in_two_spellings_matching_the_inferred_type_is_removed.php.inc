<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\UnnamedTwoSpellings;

final class Order
{
}

function order(): Order
{
    return new Order();
}

function run(): void
{
    /**
     * @var Order
     * @phpstan-var Order
     */
    $order = order();
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\UnnamedTwoSpellings;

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
