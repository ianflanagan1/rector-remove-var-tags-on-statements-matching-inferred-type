<?php

declare(strict_types=1);

namespace IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType;

use PhpParser\Node\Expr;
use PhpParser\Node\Expr\Variable;

/**
 * What a statement's var tag gives a type to, as an expression: a variable, or the expression
 * a return statement returns. PHPStan's type for it is read at each point, with the tag and
 * without it; at the main point, the tag's type is compared with PHPStan's type without it.
 */
final readonly class Target
{
    /**
     * @param list<Point> $points
     */
    private function __construct(
        public Expr $expression,
        public array $points,
        public Point $mainPoint,
    ) {
    }

    /**
     * @param list<Point> $points
     */
    public static function variable(string $name, array $points, Point $mainPoint): self
    {
        return new self(expression: new Variable($name), points: $points, mainPoint: $mainPoint);
    }

    public static function returnedExpression(Expr $expression): self
    {
        return new self(expression: $expression, points: [Point::Statement], mainPoint: Point::Statement);
    }
}
