<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\SpellingPsalm;

final class Order
{
}

function order(): Order
{
    return new Order();
}

function run(): void
{
    /** @psalm-var Order $order */
    $order = order();
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\SpellingPsalm;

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
