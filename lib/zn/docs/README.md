# libzn
libzn is a lightweight, freestanding C utility library developed as the runtime/backend foundation for the zinc programming language and compiler.

It provides fundamental types, integer operations, floating-point utilities, string handling, and eventually memory management and data structures.

## Project goals
- Freestanding, Explicit, Lightweight and Self Contained
- Build a reliable utility foundation for Zinc.
- Keep the library minimal, predictable, portable, and independent of the C standard library wherever practical.
- Implement reusable data structures and memory utilities.
- Eventually support the runtime requirements of compiled Zinc programs.

###### Using `stdbool.h`, `stddef.h`, `stdint.h` and compiler-specific builtins for certain floating-point operations.
