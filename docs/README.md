# zinc
A zero-dependency C23 lexer built from scratch for a custom programming language.

I started this project to get hands-on experience with C, compiler design, low-level memory management, and performance engineering.

## Features
- **Zero Dependencies** - Built entirely with standard C23.
- **Single-Pass Lexing** - Scans source buffers directly using byte cursors.
- **Compact Token Layout** - Uses compact 8-byte token structures for better cache locality.
- **Position Tracking** - Stores newline offsets for fast line/column resolution via binary search.
- **Rich Token Set** - Supports multi-character operators, integer, float, string, and character literals, plus hex/octal/binary numbers with language keywords.

## Architecture
- `src/include/types.h` - Fixed-width integer types and status codes.
- `src/include/token.h` - Token types, flags, and token buffer layouts.
- `src/include/lexer.h` - Lexer state, cursor logic, and token matching routines.
- `src/include/config.h` - Compiler configuration and version details.
- `src/include/args.h` - Command line argument parser.
- `docs/TOKENS` - Token definitions for the lexer.
- `docs/sample.zn` - Sample source file exercising the lexer token set.

## Testing
The `test.sh` script runs tests from `src/test.c` file. 

## Building and Running
The `build.sh` script provides commands for building zinc in debug and release configurations. Running it without arguments displays the usage instructions.

```bash
# Build
./scripts/build.sh release
# Test
./scripts/test.sh
# Display help message (and usage information)
./zinc -h
```

> Premature optimization IS the root of all evil.
