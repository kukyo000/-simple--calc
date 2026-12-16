# 'simple'-calc

A command-line calculator written in C++ that takes a whole expression as a single string, like `(-2*-3(48+5.7)+5)/4`, and evaluates it. There's no fixed number of operands or operators: type as many as you want, with nested parentheses, decimals, unary minus and implicit multiplication, and it returns the correct answer.

It also prints the output of every stage of the pipeline (raw tokens, typed tokens, postfix form, final result), so you can see exactly how an expression gets from text to a number.

## Features

- Operators: `+` `-` `*` `/` `%` `^` (`**` also works for power)
- Parentheses and decimal numbers
- Unary minus: `-3+5`, `-2*-3`
- Implicit multiplication: `5(8*9)`, `(2+3)(4+1)`, `(2+3)4`
- Errors for mismatched parentheses, malformed numbers, and division or modulo by zero
- Interactive loop; type `exit` or `quit` to leave

## How it works

The expression goes through four stages, each one a separate function:

1. **Tokenize:** walks the string character by character and splits it into number, operator and parenthesis pieces. Whitespace is skipped, `**` is rewritten to `^`, and a `*` is inserted wherever multiplication is implied (a number or `)` followed by `(`, or `)` followed by a number).
2. **Convert:** turns each piece into a typed token: a `struct` with a `tokenkind` enum (number, operator, left paren, right paren) and a `std::variant<int, double, char>` value. Numbers become `int` or `double` depending on whether they contain a decimal point. A `-` is marked as unary (`~`) when it appears at the start, after an operator, or after `(`.
3. **To postfix:** the Shunting-Yard algorithm. A stack holds operators, and a precedence and associativity table decides what gets popped first (`^` and unary minus are right-associative, the rest are left-associative). Parentheses are matched here, so unbalanced ones are reported as errors.
4. **Evaluate:** scans the postfix list left to right with a stack of numbers. Each operator pops its operands and pushes the result. The operators themselves live in a `std::map` of lambdas, so adding a new one means adding one entry.

## Build and run

Requires a C++17 compiler (uses `std::variant`).

```bash
g++ -std=c++17 lex_calc.cpp -o lex_calc
./lex_calc        # on Windows PowerShell: .\lex_calc
```

## Example

```
Enter a valid equation: (-2*-3(48+5.7)+5)/4
input: (-2*-3(48+5.7)+5)/4

[1] tokenized:
  '(' '-' '2' '*' '-' '3' '*' '(' '48' '+' '5.7' ')' '+' '5' ')' '/' '4'

[2] converted (infix tokens):
  [leftparen: (]  [operator: ~]  [number: 2]  [operator: *]  [operator: ~]  [number: 3]  [operator: *]  [leftparen: (]  [number: 48]  [operator: +]  [number: 5.7]  [rightparen: )]  [operator: +]  [number: 5]  [rightparen: )]  [operator: /]  [number: 4]

[3] postfix conversion:
  2 ~ 3 ~ * 48 5.7 + * 5 + 4 /

[4] final result: 81.8
```

(`~` is the internal symbol for unary minus.)

## Future scope

If i decide to come back to this then the plan is to grow this from a basic calculator into a universal one that can solve equations from any field, one simple step at a time:

- Trigonometry, then algebra, and onward from there
- Functions such as `sin`, `log` and `pow`
- Natural-language input, so the pipeline can pick out numbers and operators from words: `two plus two minus five thousand`, or `two plus 2 hundred divided by negative 4`

## Background

I'd done some academic C++ exercises before, such as the Fibonacci sequence, recursive factorial functions, and matrix multiplication with 2D arrays. After that I moved on to other things: data pipelines with Python, cybersecurity, networking, malware analysis and reverse engineering.

Eventually I wanted real proficiency in a legacy low-level language. I chose C++ because it's largely a superset of C, which matters because I plan to contribute to the Linux kernel or legacy systems that are largely written in c or c++, and because it has promising successors like Zig and Rust. This calculator is how I got back into C++: tokenizing, parsing, stacks, `std::variant`, lambdas and error handling, all in one small project.