# ZINC
- A zero-dependency C23 lexer built from scratch for a custom programming language.
- Zinc is a systems-level project focused on compiler fundamentals, efficient lexical analysis, low-level memory management, and performance-conscious C programming.

## Features
- **Zero Dependencies**: No external runtime dependencies.
- **Single-Pass Lexing**: Scans source buffers directly using byte cursors.
- **Position Tracking**: Stores newline offsets for efficient line/column resolution using binary search.
- **Rich Token Set**: Supports operators, identifiers, keywords, numeric literals, strings, and character literals.
- **Multiple Numeric Bases**: Supports decimal, hexadecimal, octal, and binary literals.
- **Strict Builds**: Separate debug and release configurations with extensive compiler diagnostics.

## Requirements
- Clang with C23 support
- POSIX-compatible shell
- Git
- clang-format (code formatting only)

## Clone, Build & Run
- The `sh` script provides commands for synchronizing Git submodules, building Zinc in debug and release configurations, formatting source and header files, running lexer tests, and other development tasks. Running it without arguments displays the available commands and usage instructions.

```sh
# Clone the repository
git clone https://github.com/skhushal/zinc

# Change directory
cd zinc

# Display available commands and usage information
./sh

# Initialize and update Git submodules (libzn, ...)
./sh sync

# Build in release mode
./sh build release

# Run the executable
./zinc -h

# Try the sample source
./zinc -e=tokens -f=docs/sample.zn
```

## Contributing
- Contributions, bug reports, and suggestions are welcome. Feel free to open an issue or submit a pull request.
- Run `./sh fmt` before staging your changes.
- Run `./sh test` where applicable (the test suite is currently incomplete) before submitting a pull request.

## Development
- Prefer correctness over premature optimization.
- Keep interfaces small and explicit.
- Avoid unnecessary dependencies.
- Make memory ownership and allocation behavior predictable.
- Treat compiler warnings and sanitizers as part of the development process.
- Premature optimization IS the root of all evil.

## License
- See LICENSE for details.
