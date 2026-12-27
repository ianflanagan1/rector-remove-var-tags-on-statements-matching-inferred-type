<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ExpressionNamed;

final class Order
{
    public function ship(): void
    {
    }
}

function run(Order $order): void
{
    /** @var Order $order */
    $order->ship();
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ExpressionNamed;

final class Order
{
    public function ship(): void
    {
    }
}

function run(Order $order): void
{
    $order->ship();
}

?>
