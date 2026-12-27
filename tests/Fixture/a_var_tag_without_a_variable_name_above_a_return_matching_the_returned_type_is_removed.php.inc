<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ReturnUnnamed;

final class Order
{
}

function order(): Order
{
    return new Order();
}

function run(): Order
{
    /** @var Order */
    return order();
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ReturnUnnamed;

final class Order
{
}

function order(): Order
{
    return new Order();
}

function run(): Order
{
    return order();
}

?>
