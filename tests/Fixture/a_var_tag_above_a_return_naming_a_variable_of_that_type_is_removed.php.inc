<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ReturnNamed;

final class Order
{
}

function run(Order $order): Order
{
    /** @var Order $order */
    return $order;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ReturnNamed;

final class Order
{
}

function run(Order $order): Order
{
    return $order;
}

?>
