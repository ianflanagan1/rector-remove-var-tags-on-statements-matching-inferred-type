<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\SpellingPhan;

final class Order
{
}

function order(): Order
{
    return new Order();
}

function run(): void
{
    /** @phan-var Order $order */
    $order = order();
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\SpellingPhan;

final class Order
{
}

function order(): Order
{
    return new Order();
}

function run(): void
{
    $order = order();
}

?>
