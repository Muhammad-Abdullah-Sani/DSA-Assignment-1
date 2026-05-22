# DSA Assignment 1

## Expression Conversion and Evaluation

This program converts an infix expression into postfix notation and evaluates the postfix expression using user-provided values.

---

## Features

- Supports operators:
  - `+`
  - `-`
  - `*`
  - `/`

- Supports brackets:
  - `()`
  - `[]`
  - `{}`

- Supports:
  - Integer constants
  - Variable names

- Converts infix expression to postfix notation
- Takes variable values from user
- Evaluates postfix expression
- Handles:
  - Syntax errors
  - Runtime errors
  - Logical errors

---

## Compilation

Normal compilation:

```bash
g++ ass1.cpp -o ass1.exe
```

If you get linker problems, use:

```bash
g++ ass1.cpp -o ass1.exe -B C:\msys64\ucrt64\bin\
```

---

## Run

```bash
.\ass1.exe
```

---

## Example

### Input

```text
a+b*(c+2)
```

### Variable Input (printed to stderr)

```text
Enter value for a: 3
Enter value for b: 5
Enter value for c: 2
```

### Output (printed to stdout)

```text
a b c 2 + * +
23
```

---

## Exit Codes

| Exit Code | Meaning |
| --- | --- |
| 0 | Successful execution |
| 1 | Syntax error |
| 2 | Runtime error |
| 3 | Logical error |

---

## Useful Commits

1. Initial repository setup
2. Added ass1.cpp solution
3. Improved error handling, safer peek function, and fixed stdout/stderr output
4. Completed README documentation
