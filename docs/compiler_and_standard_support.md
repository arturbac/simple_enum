# Compiler and Standard Support for simple_enum

## Overview

`simple_enum` is designed with modern C++ practices in mind, emphasizing efficiency and ease of use for compile-time enumeration handling. This document outlines the compiler support and C++ language standards compatibility for `simple_enum`.

## Compiler Support

`simple_enum` is actively developed and tested with a focus on compatibility with the following compilers:

- **Clang**: Clang 22 is the minimum; Clang 23 is tested too, both with libc++ and libstdc++.
- **GCC**: GCC 15 is the minimum; GCC 16 is tested too.
- **MSVC**: Tested with CI to ensure compatibility with Microsoft Visual Studio's compiler, MSVC.


## C++ Language Standard

`simple_enum` requires the **C++23 standard**. The build needs CMake 3.31.

## Future Compatibility

The development team is committed to maintaining compatibility with upcoming C++ standards and compiler versions. As new standards are finalized and compiler support for these standards evolves, `simple_enum` will be updated to utilize new language features that can enhance its functionality and performance.

## Getting Help

If you encounter any issues related to compiler compatibility or have suggestions for improving `simple_enum`'s support for various C++ standards, please [open an issue](https://github.com/arturbac/simple_enum/issues) on our GitHub repository. Community feedback is invaluable in making `simple_enum` more robust and versatile.

