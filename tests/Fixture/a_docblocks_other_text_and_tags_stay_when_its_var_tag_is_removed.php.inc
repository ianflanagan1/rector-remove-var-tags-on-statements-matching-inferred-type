<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\OtherText;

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
     * The order to ship.
     *
     * @var Order $order
     * @see order()
     */
    $order = order();
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\OtherText;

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
     * The order to ship.
     *
     * @see order()
     */
    $order = order();
}

?>
