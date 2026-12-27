<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\TwoDocblocks;

final class Order
{
}

function order(): Order
{
    return new Order();
}

function run(): void
{
    /** @var Order $order */
    /** @var Order $order */
    $order = order();
}

?>
