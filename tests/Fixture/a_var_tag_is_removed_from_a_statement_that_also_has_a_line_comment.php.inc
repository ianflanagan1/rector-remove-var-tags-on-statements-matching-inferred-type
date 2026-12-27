<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\LineComment;

final class Order
{
}

function order(): Order
{
    return new Order();
}

function run(): void
{
    // the order to ship
    /** @var Order $order */
    $order = order();
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\LineComment;

final class Order
{
}

function order(): Order
{
    return new Order();
}

function run(): void
{
    // the order to ship
    $order = order();
}

?>
