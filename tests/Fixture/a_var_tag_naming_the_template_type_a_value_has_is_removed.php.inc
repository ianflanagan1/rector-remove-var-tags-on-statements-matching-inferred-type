<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\TemplateType;

/**
 * @template T
 * @param T $value
 * @return T
 */
function identity(mixed $value): mixed
{
    /** @var T $copy */
    $copy = $value;

    return $copy;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\TemplateType;

/**
 * @template T
 * @param T $value
 * @return T
 */
function identity(mixed $value): mixed
{
    $copy = $value;

    return $copy;
}

?>
