<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\StaticVariable;

function run(): void
{
    /** @var mixed $count */
    static $count = 0;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\StaticVariable;

function run(): void
{
    static $count = 0;
}

?>
