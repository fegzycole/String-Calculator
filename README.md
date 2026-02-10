# C++ Calculator

A simple C++ calculator that evaluates arithmetic expressions with support for addition (+), subtraction (-), multiplication (_), division (/), operator precedence, parentheses, unary minus, implicit multiplication (e.g., 2(3+4) → 2_(3+4)), and input sanitization. Implemented in modern C++17 with a comprehensive Google Test suite.

## Features

- Arithmetic operations: +, -, \*, /
- Correct operator precedence
- Parentheses and nested expressions
- Unary minus for negative numbers
- Sanitization of spaces and implicit multiplication
- Validation of malformed expressions, invalid characters, division by zero, and mismatched parentheses
- Unit tested using Google Test

## Project Structure

```
Calculator/
├─ include/
│  └─ calculator.h
├─ src/
│  ├─ calculator.cpp
│  └─ main.cpp
├─ tests/
│  └─ calculator_test.cpp
├─ CMakeLists.txt
└─ README.md
```

## Building

Requires C++17 and CMake 3.11+. Build with:

```
git clone <repo-url>
cd Calculator
mkdir build
cd build
cmake ..
cmake --build .
ctest --verbose
```

## Usage

### Interactive CLI

```
./calculator
Please enter your input:
(2+3)*4
Result: 20
```

### Programmatically in C++

```cpp
#include <iostream>
#include "calculator.h"
int main() {
    Calculator calc;
    calc.setInput("2*(3+4)");
    double result = calc.calculate();
    std::cout << "Result: " << result << std::endl;
    return 0;
}
```

## Testing

The project includes a Google Test suite covering basic arithmetic, operator precedence, parentheses, unary minus, sanitization, invalid inputs, and division by zero. Run tests with:

```
cd build
ctest --verbose
```

## Example Test Cases

```cpp
Calculator c;
c.setInput("2+3");
assert(c.calculate() == 5);
c.setInput("(2+3)*4");
assert(c.calculate() == 20);
c.setInput("-5+10");
assert(c.calculate() == 5);
c.setInput("3(4+5)");
assert(c.calculate() == 27);
```

## Requirements

- C++17 compatible compiler (GCC, Clang, MSVC)
- CMake 3.11 or higher
- Google Test (automatically fetched via CMake)

## License

MIT License. Free to use and modify.

## Notes

- Supports decimal numbers but not scientific notation
- Unary minus is supported at the start of an expression or after an operator or opening parenthesis
- Implicit multi
