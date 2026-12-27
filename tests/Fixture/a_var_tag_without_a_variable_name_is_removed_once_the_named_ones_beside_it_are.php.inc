<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\MixedNamesAllMatching;

final class Order
{
}

function order(): Order
{
    return new Order();
}

function run(int $id): void
{
    /**
     * @var Order
     * @var int $id
     */
    $order = order();
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\MixedNamesAllMatching;

final class Order
{
}

function order(): Order
{
    return new Order();
}

function run(int $id): void
{
    $order = order();
}

?>
