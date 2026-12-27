<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\InClosure;

function run(): void
{
    $parse = static function (string $name): int {
        /** @var int $number */
        $number = intval($name);

        return $number;
    };
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\Tests\Fixture\InClosure;

function run(): void
{
    $parse = static function (string $name): int {
        $number = intval($name);

        return $number;
    };
}

?>
