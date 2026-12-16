# Unit and Number-Base Converter (C)

A menu-driven command-line **Unit and Number-Base Converter** written in C for low-level programming practice.

## Project Goals

- **Unit Conversions**: Temperature (Celsius / Fahrenheit) and Distance (Kilometres / Miles)
- **Number-Base Conversions**: Integer conversions across Decimal, Binary, and Hexadecimal (including manual decimal-to-binary conversion via repeated division and remainders)
- **Core Concepts Practiced**: Functions, loops, integer and floating-point arithmetic, formatted I/O, base conversion algorithms, and menu-driven CLI design

## Build & Run

Using GCC (MinGW on Windows):

```bash
gcc -Wall -Wextra -Werror convert.c -o convert.exe
./convert.exe
```

On Linux/macOS:

```bash
gcc -Wall -Wextra -Werror convert.c -o convert
./convert
```

## Project Structure

- `convert.c` — C source file
- `README.md` — Project documentation and build guide
- `.gitignore` — Ignores compiled binaries and editor/OS files
