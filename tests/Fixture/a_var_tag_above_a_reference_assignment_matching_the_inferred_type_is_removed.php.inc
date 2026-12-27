<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ReferenceAssignment;

function run(int $id): void
{
    /** @var int $alias */
    $alias = &$id;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\ReferenceAssignment;

function run(int $id): void
{
    $alias = &$id;
}

?>
