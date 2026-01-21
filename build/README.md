# Build Directory

This directory contains compiled executables for the C++ Concurrency examples.

## Building Examples

### Build all examples
```bash
make all
```

### Build a specific file
```bash
make file SRC=../chapter02-managing-threads/main.cpp
```

### Clean build artifacts
```bash
make clean
```

## Compiler Flags

- `-std=c++17`: Use C++17 standard
- `-Wall -Wextra`: Enable all warnings
- `-pthread`: Enable threading support
- `-fsanitize=address`: Enable address sanitizer for debugging
- `-g`: Include debug symbols
