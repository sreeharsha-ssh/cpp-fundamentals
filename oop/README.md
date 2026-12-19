# Object-Oriented Programming

## Basic Classes

This example demonstrates the fundamentals of C++ classes,
constructors, destructors, and object lifetime.

### Concepts Covered

- Class declaration and implementation
- Header guards
- Constructors and destructors
- Member variables and functions
- Scope resolution operator
- Object lifetime

### Key Observations

- Constructors are called when objects are initialized.
- Destructors are called when objects go out of scope.
- Local objects are destroyed in reverse order of construction.

### Build and Run

Navigate to `examples/basic-class` and execute:

```bash
clang++ -std=c++17 -Wall -Wextra main.cpp Student.cpp -o prog
./prog
```

### Examples

- [Basic Class](examples/basic-class/)

### Reference

Mike Shah - Modern C++ Series.
