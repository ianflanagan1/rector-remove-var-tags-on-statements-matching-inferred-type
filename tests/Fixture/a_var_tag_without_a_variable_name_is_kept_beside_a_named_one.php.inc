<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\MixedNames;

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
     * @var string $id
     */
    $order = order();
}

?>
