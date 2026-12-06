```ebnf
predicate ::= or_expr END

or_expr      ::= and_expr ("OR" and_expr)*
and_expr     ::= not_expr ("AND" not_expr)*
not_expr     ::= "NOT" not_expr | primary_bool

primary_bool ::= comparison | '(' or_expr ')'

comparison   ::= value (comp_op value)?
comp_op      ::= "==" | "!=" | "<" | "<=" | ">" | ">="

value        ::= INTEGER | IDENTIFIER

```

## Lexical rules

- **INTEGER**: a signed 64-bit decimal literal. An optional `-` directly before the digits is part of the literal (`-5`). Range: `-9223372036854775808` to `9223372036854775807`.
- **IDENTIFIER**: starts with a letter or `_`, followed by letters, digits, or `_`. Case-sensitive. It names a column.
- **Keywords** `AND`, `OR`, `NOT`: case-insensitive and reserved, so they cannot be identifiers.
- **Whitespace** between tokens is ignored.
- **END**: marks the end of input.

## Precedence (highest first)

| Priority | Construct   | Operators                   | Associativity                 |
| -------- | ----------- | --------------------------- | ----------------------------- |
| 1        | Grouping    | `( ... )`                   | n/a                           |
| 2        | Comparison  | `==` `!=` `<` `<=` `>` `>=` | non-associative (no chaining) |
| 3        | Logical NOT | `NOT`                       | right to left                 |
| 4        | Logical AND | `AND`                       | left to right                 |
| 5        | Logical OR  | `OR`                        | left to right                 |

`NOT a > 5` means `NOT (a > 5)`. `a OR b == 1 AND c == 2` means `a OR ((b == 1) AND (c == 2))` when `a` is itself a comparison.

## Semantics

- All comparisons are signed 64-bit.
- `AND` and `OR` short-circuit, left to right.
- Logic is two-valued (true or false). There is no NULL.
- Operand shapes allowed: column vs constant, constant vs column, column vs column, constant vs constant.

## Limits

- Maximum nesting depth: 256 levels (parentheses and `NOT`).
- Every column name must exist in the schema (checked by the binder, not the parser).

## Errors

- **Lexer errors:** unknown character, a lone `=` or `!`, integer out of range, letters directly after digits (`5x`), `-` not followed by a digit.
- **Parser errors:** missing operand (`a >`), missing comparison (`a AND b`), chained comparison (`a < b < c`), unmatched parenthesis, trailing tokens, empty input, nesting too deep.
- **Binder errors:** unknown column.
