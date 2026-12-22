# Expression Calculator with Variables and Functions

A command-line calculator written in C++17. It reads mathematical expressions as text, parses them into a syntax tree, and evaluates them. It respects operator precedence and associativity, supports parentheses, stores results in named variables, and provides built-in functions such as `sqrt` and `max`.

The core idea is a small **interpreter pipeline**: raw text becomes tokens, tokens become an abstract syntax tree (AST), and the tree is evaluated against an environment of variables. Each stage is its own component, and each only talks to the stage next to it.

- **Language:** C++17, no external libraries
- **Estimated build time:** 1 to 2 hours

## Table of Contents

1. [Goals and Non-Goals](#goals-and-non-goals)
2. [Building and Running](#building-and-running)
3. [Expected Behavior](#expected-behavior)
4. [System Components](#system-components)
5. [Component Relationships](#component-relationships)
6. [Grammar](#grammar)
7. [Requirements](#requirements)
8. [File Layout](#file-layout)
9. [Implementation Order](#implementation-order)
10. [Acceptance Tests](#acceptance-tests)
11. [Common Pitfalls](#common-pitfalls)
12. [Stretch Goals](#stretch-goals)

## Goals and Non-Goals

### Goals

- Learn the classic lexer, parser, and evaluator pipeline.
- Implement a recursive-descent parser that encodes operator precedence in its structure.
- Represent an expression as an AST with polymorphic nodes and clear ownership.
- Report errors precisely (what went wrong and where) without crashing.

### Non-Goals

- No user-defined functions, loops, or conditionals (stretch goal only).
- No complex numbers, big integers, or units.
- No saving state between runs.

## Building and Running

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -o calc *.cpp
./calc
```

For debugging, add `-g -fsanitize=address,undefined`.

## Expected Behavior

The program shows a prompt (`> `), reads one line, evaluates it, prints the result or an error, and repeats until `exit` or end-of-file.

### Expression Features

| Feature | Examples | Notes |
|---|---|---|
| Numbers | `42`, `3.14`, `.5`, `2e3` | All values are `double`. |
| Binary operators | `+` `-` `*` `/` `%` `^` | `%` is floating-point remainder (`std::fmod`). `^` is exponentiation. |
| Unary minus and plus | `-5`, `+3`, `- -2` | |
| Parentheses | `(1 + 2) * 3` | Override precedence. |
| Variables | `x`, `total_2` | Identifiers start with a letter or underscore, then letters, digits, or underscores. |
| Assignment | `x = 3 + 4` | Stores the result and prints it. |
| Function calls | `sqrt(16)`, `max(2, 9, 4)` | Arguments are full expressions. |
| Last result | `ans` | Automatically holds the most recent result. |
| Constants | `pi`, `e` | Predefined variables. They may be overwritten or protected (your choice, but be consistent). |

### Precedence and Associativity

From highest to lowest binding:

| Level | Operators | Associativity |
|---|---|---|
| 1 | parentheses, function calls | |
| 2 | `^` | right (`2^3^2` is `2^(3^2)` = 512) |
| 3 | unary `-` `+` | right |
| 4 | `*` `/` `%` | left |
| 5 | `+` `-` | left |
| 6 | `=` (assignment, only with a variable on the left) | right |

A consequence worth noting: `-2^2` is `-(2^2)` = -4, because `^` binds tighter than unary minus.

### Built-in Functions

| Function | Arguments | Result |
|---|---|---|
| `sqrt(x)` | 1 | square root; error if x < 0 |
| `abs(x)` | 1 | absolute value |
| `sin(x)`, `cos(x)`, `tan(x)` | 1 | trigonometry in radians |
| `log(x)` | 1 | natural log; error if x <= 0 |
| `floor(x)`, `ceil(x)` | 1 | rounding |
| `pow(x, y)` | 2 | same as `x ^ y` |
| `min(a, b, ...)`, `max(a, b, ...)` | 1 or more | smallest / largest |

A wrong argument count is an error.

### Meta Commands

Lines beginning with a recognized word are handled before expression parsing:

| Command | Behavior |
|---|---|
| `vars` | Lists all variables and values, sorted by name. |
| `help` | Prints a short guide to syntax and functions. |
| `exit` | Terminates the program. |

### Output Format

- Print results using `std::setprecision(10)` with default float formatting, so `0.1 + 0.2` prints `0.3` and `1/3` prints `0.3333333333`.
- Whole numbers print without a decimal point (`2 + 3` prints `5`, not `5.000000`).
- Assignment prints the assigned value.
- Empty lines print nothing.

### Error Handling

Errors never crash the program or change any variable. Each error prints one line beginning with `error:` and, for syntax problems, a caret pointing at the offending position.

```
> 3 + * 4
error: unexpected '*'
  3 + * 4
      ^
> 10 / 0
error: division by zero
> foo + 1
error: undefined variable 'foo'
> sqrt(1, 2)
error: sqrt expects 1 argument, got 2
> (1 + 2
error: expected ')'
  (1 + 2
        ^
> 3 = 4
error: left side of '=' must be a variable
```

### Example Session

```
> 2 + 3 * 4
14
> (2 + 3) * 4
20
> 2 ^ 3 ^ 2
512
> -2 ^ 2
-4
> radius = 5
5
> area = pi * radius ^ 2
78.53981634
> sqrt(ans)
8.862269255
> max(1, area, 10)
78.53981634
> vars
ans = 8.862269255
area = 78.53981634
e = 2.718281828
pi = 3.141592654
radius = 5
> exit
```

## System Components

The system is a pipeline of five components plus a shared error type. Data moves strictly left to right.

```
text --> Lexer --> tokens --> Parser --> AST --> Evaluator --> number
                                                   ^
                                                   |
                                              Environment
```

### Token (data type)

A small struct describing one lexical unit.

- `type`: an enum such as `Number`, `Identifier`, `Plus`, `Minus`, `Star`, `Slash`, `Percent`, `Caret`, `LParen`, `RParen`, `Comma`, `Assign`, `End`.
- `text`: the original characters (useful for error messages).
- `value`: the numeric value, meaningful only for `Number`.
- `position`: the index in the input line where the token starts (used for the error caret).

### Lexer

**Responsibility:** Convert a line of text into a `std::vector<Token>`, ending with an `End` token. It skips whitespace, recognizes numbers (including decimals and exponents) and identifiers, and rejects characters it doesn't understand.

**Input:** `std::string`. **Output:** `std::vector<Token>`.
**Knows about:** Token, Error. **Does not know about:** grammar, precedence, variables.

### AST (Node types)

The tree that represents the structure of an expression. Suggested node kinds:

| Node | Holds | Example |
|---|---|---|
| `NumberNode` | a `double` | `3.5` |
| `VariableNode` | a name | `radius` |
| `UnaryNode` | operator, one child | `-x` |
| `BinaryNode` | operator, left child, right child | `a * b` |
| `AssignNode` | variable name, value child | `x = 5` |
| `CallNode` | function name, vector of argument children | `max(1, 2)` |

Implementation options: a base class `Node` with virtual `evaluate(Environment&)`, or a `std::variant` of node structs with `std::visit`. Either is fine. Children are owned through `std::unique_ptr<Node>` so the tree frees itself.

Every node should remember a `position` so runtime errors (like division by zero) can also point back at the source if you choose to support that.

### Parser

**Responsibility:** Turn the token vector into an AST using recursive descent. Each grammar rule is one function, and precedence is encoded by which function calls which.

**Input:** `std::vector<Token>`. **Output:** `std::unique_ptr<Node>` (the root).
**Knows about:** Token, AST nodes, Error. **Does not know about:** evaluation or variable values.

The parser must verify that all tokens were consumed. Leftover tokens (for example `3 4`) are a syntax error.

### Environment

**Responsibility:** Store variables. Wraps a `std::unordered_map<std::string, double>` and exposes `get`, `set`, `has`, and a sorted listing for the `vars` command. It is initialized with `pi` and `e`, and updates `ans` after every successful evaluation.

**Knows about:** nothing else.

### Evaluator

**Responsibility:** Compute the numeric value of an AST against an Environment. It owns the table of built-in functions (name, accepted argument count, implementation) and all runtime checks: division by zero, undefined variables, domain errors, argument counts.

**Input:** `Node` and `Environment&`. **Output:** `double`.
**Knows about:** AST, Environment, Error. **Does not know about:** tokens, text, or the terminal.

### Error Type

A custom exception, `CalcError`, deriving from `std::runtime_error`, carrying a message and an optional source position. The Lexer, Parser, and Evaluator `throw` it. The REPL is the only place that catches it. This keeps normal control flow free of error-code checking.

### REPL

**Responsibility:** Own the terminal. It reads a line, handles meta commands, runs the pipeline inside a single `try`/`catch`, and prints either the formatted result or the formatted error (with the caret line when a position is available). It also owns number formatting.

**Knows about:** Lexer, Parser, Evaluator, Environment, CalcError.

## Component Relationships

### Dependency Diagram

Arrows mean "depends on". Notice that the pipeline stages never depend on each other's internals; they only share data types.

```
              +-----------+
              |   REPL    |  I/O, formatting, catches CalcError
              +-----+-----+
                    |
     +--------------+---------------+
     v              v               v
 +-------+      +--------+     +-----------+
 | Lexer |      | Parser |     | Evaluator |
 +---+---+      +---+----+     +-----+-----+
     |              |            |      |
     v              v            v      v
  +-------+      +-------+   +--------+ +-------------+
  | Token |      |  AST  |   |  AST   | | Environment |
  +-------+      +-------+   +--------+ +-------------+

  (all components may throw CalcError)
```

### Data Flow for One Line

Tracing `area = pi * radius ^ 2` with `radius` already set to 5:

1. **REPL** reads the line and sees it is not a meta command.
2. **Lexer** produces: `Identifier(area) Assign Identifier(pi) Star Identifier(radius) Caret Number(2) End`.
3. **Parser** builds: `Assign(area, Binary(*, Var(pi), Binary(^, Var(radius), Number(2))))`.
4. **Evaluator** evaluates the right side: `radius ^ 2` = 25, then `pi * 25` = 78.539..., stores it in the Environment under `area`, and returns the value.
5. **Evaluator/REPL** sets `ans` to the result.
6. **REPL** formats and prints `78.53981634`.

If anything throws `CalcError` along the way, control jumps straight to the REPL's `catch` and no variables change.

### Responsibility Boundaries

| Concern | Owner |
|---|---|
| Terminal input and output, number formatting, meta commands | REPL |
| Character-level recognition (numbers, names, symbols) | Lexer |
| Grammar, precedence, associativity | Parser |
| Tree structure | AST |
| Meaning: arithmetic, functions, runtime errors | Evaluator |
| Variable storage | Environment |

A useful test: you should be able to unit test the Lexer with only strings, the Parser with only token vectors, and the Evaluator with hand-built trees, none of which need a terminal.

## Grammar

This is the formal grammar the Parser implements. Each rule becomes one function.

```
statement   = assignment | expression
assignment  = IDENT "=" statement
expression  = term   { ("+" | "-") term }
term        = unary  { ("*" | "/" | "%") unary }
unary       = ("-" | "+") unary | power
power       = primary [ "^" unary ]
primary     = NUMBER
            | IDENT "(" [ expression { "," expression } ] ")"
            | IDENT
            | "(" expression ")"
```

Notes for implementation:

- `{ ... }` means "loop while the next token matches"; this produces left associativity.
- `power = primary [ "^" unary ]` is right associative because the right side recurses back into `unary`, which allows `2 ^ -1` and makes `2^3^2` group correctly.
- Assignment needs one token of lookahead: if the current token is an `Identifier` and the next is `Assign`, parse an assignment. Otherwise parse an expression. To produce the friendlier `left side of '=' must be a variable` error, report it when an `Assign` token is found after a non-assignable expression.
- Distinguish a function call from a plain variable by checking whether an `LParen` follows the identifier.

## Requirements

### Functional Requirements

| ID | Requirement |
|---|---|
| FR-1 | The program shall evaluate expressions using the precedence and associativity in the table above. |
| FR-2 | The Lexer shall accept integers, decimals, and scientific notation, and reject unknown characters with a positioned error. |
| FR-3 | The Parser shall implement the grammar above and reject trailing tokens. |
| FR-4 | The program shall support assignment, the `ans` variable, and the predefined constants `pi` and `e`. |
| FR-5 | The Evaluator shall provide all built-in functions listed above with argument count checking. |
| FR-6 | Division or modulo by zero, domain errors (`sqrt(-1)`, `log(0)`), and undefined variables shall produce a `CalcError`. |
| FR-7 | A failed evaluation shall leave all variables, including `ans`, unchanged. |
| FR-8 | Syntax errors shall display the input line and a caret under the offending position. |
| FR-9 | `vars`, `help`, and `exit` shall work as described in the meta commands table. |
| FR-10 | The program shall never crash or hang on any input, including empty, very long, or malformed lines. |

### Non-Functional Requirements

- **Language and build:** C++17, compiles with `g++ -std=c++17 -Wall -Wextra -Wpedantic` with no warnings.
- **Ownership:** no raw `new` or `delete`; AST children are owned by `std::unique_ptr`.
- **Error flow:** errors use exceptions of a single custom type, caught in one place.
- **Separation:** the Lexer, Parser, and Evaluator contain no `std::cout` or `std::cin`.
- **Recursion safety (stretch):** deeply nested input like 10,000 open parentheses should produce an error rather than overflow the stack. A simple depth counter in the Parser is enough.

## File Layout

```
calc/
  main.cpp          // creates Environment, runs REPL
  error.hpp         // CalcError
  token.hpp         // Token and TokenType
  lexer.hpp/cpp     // tokenize(const std::string&) -> vector<Token>
  ast.hpp           // Node types
  parser.hpp/cpp    // parse(const vector<Token>&) -> unique_ptr<Node>
  environment.hpp/cpp
  evaluator.hpp/cpp // evaluate(const Node&, Environment&) -> double, plus builtins
  repl.hpp/cpp      // runRepl(Environment&), formatting, error display
```

For speed, you can place the Token, Lexer, and CalcError in one file, and the AST and Parser in another, but keep the logical separation.

## Implementation Order

Build and test one stage at a time. Each stage can be checked by printing its output before the next stage exists.

| Step | Task | Approx. time |
|---|---|---|
| 1 | `CalcError`, `Token`, and the Lexer. Test by printing the token list for several inputs. | 15 min |
| 2 | AST node types, plus a Parser handling only numbers and `+ - * /` with parentheses. Print the tree (a small recursive `toString` helps debugging). | 20 min |
| 3 | Evaluator for numbers and binary and unary operators, and a minimal REPL. You now have a working calculator. | 15 min |
| 4 | Add `^` (right associative) and `%`, then verify precedence tests. | 10 min |
| 5 | Environment, variables, assignment, `ans`, `pi`, `e`, and the `vars` command. | 15 min |
| 6 | Function calls and the built-in function table. | 15 to 20 min |
| 7 | Error display with the caret line, `help`, formatting polish, and the full acceptance tests. | 15 min |

## Acceptance Tests

The project is complete when all of the following hold (expected outputs shown after `->`).

**Arithmetic and precedence**

1. `2 + 3 * 4` -> `14`
2. `(2 + 3) * 4` -> `20`
3. `10 - 4 - 3` -> `3` (left associative)
4. `100 / 10 / 5` -> `2`
5. `2 ^ 3 ^ 2` -> `512` (right associative)
6. `-2 ^ 2` -> `-4`
7. `2 ^ -1` -> `0.5`
8. `- -3` -> `3`
9. `7 % 3` -> `1`
10. `1 / 4` -> `0.25` and `0.1 + 0.2` -> `0.3`
11. `.5 + 2e1` -> `20.5`

**Variables**

12. `x = 4` -> `4`, then `x * 2` -> `8`
13. `a = b = 3` -> `3`, then `a + b` -> `6` (chained assignment)
14. `5 + 5` then `ans * 2` -> `20`
15. `pi` -> `3.141592654`
16. `vars` lists variables in sorted order.

**Functions**

17. `sqrt(16)` -> `4`
18. `max(3, 9, 4)` -> `9` and `min(3, 9, 4)` -> `3`
19. `pow(2, 10)` -> `1024`
20. `sqrt(max(1, 4) * 4)` -> `4` (nested calls and expression arguments)

**Errors (each must print an error and leave state unchanged)**

21. `10 / 0` and `5 % 0` -> division by zero
22. `sqrt(-1)` and `log(0)` -> domain error
23. `undefinedvar + 1` -> undefined variable
24. `sqrt(1, 2)` and `max()` -> wrong argument count
25. `3 +`, `* 4`, `(1 + 2`, `1 2`, `3 $ 4` -> syntax errors with a caret
26. `3 = 4` -> left side must be a variable
27. `x = 1 / 0`, then `x` still has its previous value (or is undefined if it never existed).
28. Empty line prints nothing; `exit` and end-of-file both quit cleanly.

## Common Pitfalls

- **Left associativity bugs:** using recursion instead of a loop for `+ - * /` makes `10 - 4 - 3` come out as `9` instead of `3`.
- **Unary minus placement:** if unary is below `^` in the grammar, `-2 ^ 2` evaluates to `4`. Follow the grammar above.
- **Assignment atomicity:** evaluate the right side fully before storing, so a thrown error leaves the variable untouched.
- **`ans` updates:** set it only after successful evaluation, and decide whether `vars` and plain variable reads count (a plain `x` should update `ans`; a meta command should not).
- **Number lexing:** a dot alone (`.`) or `1.2.3` should be errors, not silently misread.
- **Leftover tokens:** always check the next token is `End` after parsing, or `3 4` will be silently accepted as `3`.

## Stretch Goals

- **User-defined functions:** `f(x) = x ^ 2 + 1`, requiring a function table in the Environment and a local scope for parameters.
- **Comparison and ternary operators:** `x > 3`, `x > 3 ? 1 : 0`.
- **Implicit multiplication:** `2pi` and `3(4 + 5)`.
- **Runtime error carets:** attach positions to every AST node so division by zero points at the `/`.
- **Input history and line editing:** integrate the `readline` library.
- **Unit tests:** test the Lexer, Parser (via a tree printer), and Evaluator separately with `assert`.
- **Bitwise and integer mode:** add `&`, `|`, `<<`, and hexadecimal literals like `0xFF`.
