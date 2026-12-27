<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\TopLevel;

function number(): int
{
    return 1;
}

/** @var int $number */
$number = number();

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\TopLevel;

function number(): int
{
    return 1;
}

$number = number();

?>
