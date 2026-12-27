<?php

declare(strict_types=1);

use IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\RemoveVarTagsOnStatementsMatchingInferredTypeRector;
use Rector\Config\RectorConfig;

return RectorConfig::configure()
    ->withRules([RemoveVarTagsOnStatementsMatchingInferredTypeRector::class]);
