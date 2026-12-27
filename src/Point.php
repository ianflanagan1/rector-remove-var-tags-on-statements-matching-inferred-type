<?php

declare(strict_types=1);

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType;

/**
 * A point, relative to the statement a var tag is on, where PHPStan's type for the tag's target
 * is read
 */
enum Point
{
    /** The statement, before it runs, where PHPStan gives a tag's type to an existing variable */
    case Statement;

    /** Just after the statement */
    case AfterStatement;

    /** The start of the body of the foreach loop the tag is on */
    case StartOfLoopBody;
}
