# rector-remove-var-tags-on-statements-matching-inferred-type

A Rector rule that removes a `@var` tag on a statement when its type equals the type PHPStan infers for its target without it.

PHPStan doesn't check a `@var` tag on a statement: it takes the tag's type as true. A tag whose type PHPStan infers anyway claims nothing, so this rule removes it, and leaves only the tags that claim something PHPStan doesn't know.

## Installation

```sh
composer require --dev ianflanagan1/rector-remove-var-tags-on-statements-matching-inferred-type
```

Then add the rule to your `rector.php`:

```php
use IanFlanagan\RectorRules\RemoveVarTagsOnStatementsMatchingInferredType\RemoveVarTagsOnStatementsMatchingInferredTypeRector;

return RectorConfig::configure()
    ->withRules([RemoveVarTagsOnStatementsMatchingInferredTypeRector::class]);
```

Requires PHP 8.3+ and Rector 2.9+.

## What it changes

It reads every spelling PHPStan reads as a var tag: `@var`, `@phpstan-var`, `@psalm-var` and `@phan-var`. It compares types as PHPStan does (`Type::equals()`), after PHPStan resolves the tag, not as strings.

```php
function order(): Order {}

-/** @var Order $order */
 $order = order();
```

It works on a tag above:

- an assignment, for the variable it assigns, a variable it destructures (`[$id, $name] = …`) or the array an element is assigned to (`$ids[] = …`); a tag without a variable name works on an assignment of one variable;
- a `foreach` loop, for its value or key variable, or for the variable it iterates over;
- a `return`, for a variable the tag names, or, for a tag without a variable name, for the returned expression;
- any other expression statement, for an existing variable the tag names;
- `static` and `global`, for a variable they declare.

That covers statements in functions, methods and closures, and outside any function.

It removes the tags for a variable only when each of them, in every spelling, equals the type PHPStan infers without them. It also has PHPStan analyse the file with them and without them, and keeps them when removing them would widen the type PHPStan gives the variable at the statement, just after it, or at the start of the loop's body. Removing a tag may let PHPStan know more: a tag on a `foreach` loop's array keeps PHPStan from knowing that the array isn't empty inside the loop.

It removes only the tags. The docblock goes only when nothing is left in it; any other text or tag stays:

```php
 /**
  * The order to ship.
  *
- * @var Order $order
  * @see order()
  */
 $order = order();
```

## What it keeps

- a tag whose type differs from the inferred type, narrower or wider: `/** @var list<int> $ids */` above `$ids = ids();` where `ids()` returns `list<int|string>`, or `/** @var array<int> $ids */` where it returns `list<int>`. Removing it would change what PHPStan believes.
- the tags for a variable when the tag in one of their spellings differs from the inferred type.
- a `@psalm-var` tag whose type PHPStan can't resolve, which PHPStan skips.
- a tag PHPStan doesn't apply: one naming a variable that doesn't exist, or one on `foreach`, `static` or `global` naming a variable the statement doesn't assign or iterate over.
- a tag without a variable name on a `foreach` loop, which PHPStan can give to the variable it iterates over as well as to its value; on a bare `return`; and on an expression statement that assigns no single variable.
- a tag without a variable name beside named ones, since PHPStan reads only the tags without a name when there are any, and removing those would bring the named ones into effect. Once the named ones are removed, Rector's next pass over the file removes it.
- every tag on a statement with more than one docblock, since PHPStan reads them all and Rector only the last.

## Cost

Each decision has PHPStan analyse the whole file twice, so a file with many tags takes a while.

## Development

The tools come from [devbox](https://www.jetify.com/devbox) and the tasks from [Task](https://taskfile.dev):

```sh
devbox run -- task setup   # once after cloning: install the Composer dependencies and turn on the git pre-commit hook
devbox run -- task check   # PHP-CS-Fixer, PHPStan, PHPUnit and Infection, failing on any problem
```

Before each commit the hook runs `task pre-commit`, which formats with PHP-CS-Fixer, then runs PHPStan and PHPUnit; Infection runs only in `task check`. Stage everything first (`git add -A`): the hook refuses a commit that leaves changes unstaged or files untracked.

To run parallel Claude Code sessions, each in its own worktree, start each with `task agent:start` from the repository root. That needs the agent-worktrees repository checked out at `~/projects/go/agent-worktrees`; the other tasks work without it.

The test in `tests/` is built on Rector's `AbstractRectorTestCase` and runs every fixture in `tests/Fixture/`. Each is a `.php.inc` file holding code before the rule, then a `-----` line and the code the rule should produce; a fixture without a `-----` line holds code the rule must leave unchanged. Infection needs a coverage driver such as pcov, and fails unless the tests kill every mutant. `tests/bootstrap.php` loads every class of `src/` before the tests run: PHPStan's file stream wrapper, which Rector runs while it reflects, would otherwise unhook Infection's from a class first loaded during a rule run, and that class's mutants would never run.

## License

MIT
