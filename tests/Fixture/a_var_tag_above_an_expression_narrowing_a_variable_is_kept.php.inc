<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ExpressionNarrowing;

final class Order
{
    public function ship(): void
    {
    }
}

function run(?Order $order): void
{
    /** @var Order $order */
    $order->ship();
}

?>
