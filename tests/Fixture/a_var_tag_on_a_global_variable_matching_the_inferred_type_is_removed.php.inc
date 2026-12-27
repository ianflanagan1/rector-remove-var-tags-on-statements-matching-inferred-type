<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\GlobalVariable;

function run(): void
{
    /** @var mixed $config */
    global $config;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\GlobalVariable;

function run(): void
{
    global $config;
}

?>
