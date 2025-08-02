# Expression Evaluator in C++

This project is a simple expression evaluator built in C++. It parses and evaluates basic mathematical expressions using the Shunting Yard algorithm to convert infix notation to postfix (Reverse Polish Notation), then evaluates the result using a stack-based approach.

---

## Features

- Parses expressions with:
  - Integers
  - Basic arithmetic operators: `+ - * / % ^`
  - Parentheses for precedence
- Tokenizes input into types: `INT`, `CHAR`, `MATH`, `UNKNOWN`
- Converts infix to postfix using operator precedence
- Evaluates postfix expressions using a stack
- Handles multi-digit numbers and operator precedence correctly
- Ignores unsupported characters (optional extension point)

---

## Example

**Input:**
```
(2 + 3) * 4 ^ 2
```

**Output:**
```
Result : 80
```

---

## Files

- `RParser.hpp`: Tokenizes the input string into categories.
- `main.cpp`: Contains the core logic for parsing, postfix conversion, and evaluation.
- `README.md`: This file.

---

## How to Build

```bash
g++ main.cpp -o calculator
./calculator
```

---

## Notes

- This project only supports positive integers.
- Unary operators (like `-5`) are not currently handled.
- You can extend it to support floating-point numbers or functions like `sin`, `cos`, etc.

---

## TODO

- [ ] Support floating-point numbers
- [ ] Properly handle negative numbers and unary operators
- [ ] Add functions like sqrt, sin, cos
- [ ] Improve error handling and user feedback
- [ ] Implement variable declaration and assignment
- [ ] Add advanced mathematical operators and constants
- [ ] Enhance user interface or CLI experience

---
