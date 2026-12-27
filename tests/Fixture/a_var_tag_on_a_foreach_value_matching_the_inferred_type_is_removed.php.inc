<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ForeachValue;

final class Order
{
}

/**
 * @param list<Order> $orders
 */
function run(array $orders): void
{
    /** @var Order $order */
    foreach ($orders as $order) {
        echo 1;
        echo 2;
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ForeachValue;

final class Order
{
}

/**
 * @param list<Order> $orders
 */
function run(array $orders): void
{
    foreach ($orders as $order) {
        echo 1;
        echo 2;
    }
}

?>
