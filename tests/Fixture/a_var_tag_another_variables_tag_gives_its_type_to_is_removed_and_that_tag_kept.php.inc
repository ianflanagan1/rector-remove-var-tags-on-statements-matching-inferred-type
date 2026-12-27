<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\OtherTagInEffect;

final class Order
{
}

function run(mixed $raw): void
{
    /**
     * @var Order $raw
     * @var Order $order
     */
    $order = $raw;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\OtherTagInEffect;

final class Order
{
}

function run(mixed $raw): void
{
    /**
     * @var Order $raw
     */
    $order = $raw;
}

?>
