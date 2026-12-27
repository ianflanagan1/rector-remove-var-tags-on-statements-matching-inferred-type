<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\Method;

final class Order
{
}

final class Orders
{
    public function first(): Order
    {
        return new Order();
    }

    public function ship(): void
    {
        /** @var Order $order */
        $order = $this->first();
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\Method;

final class Order
{
}

final class Orders
{
    public function first(): Order
    {
        return new Order();
    }

    public function ship(): void
    {
        $order = $this->first();
    }
}

?>
