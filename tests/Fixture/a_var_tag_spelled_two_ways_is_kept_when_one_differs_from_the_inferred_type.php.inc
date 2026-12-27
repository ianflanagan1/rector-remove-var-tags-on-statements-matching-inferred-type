<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\TwoSpellings;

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
     * @var Order $order
     * @phpstan-var Order|null $order
     */
    $order = order();
}

?>
