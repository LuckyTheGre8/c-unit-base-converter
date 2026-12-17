# Scientific Unit & Number-Base Converter (C)

A modular, menu-driven and CLI-capable **Scientific Unit & Number-Base Converter** written in C11.

## Features

### 1. Scientific Unit Converter (11 Physical Quantities)
- **Temperature**: `C` (Celsius), `F` (Fahrenheit), `K` (Kelvin), `R` (Rankine) — with physical absolute-zero validation
- **Length**: `nm`, `um`, `mm`, `cm`, `m`, `km`, `in`, `ft`, `yd`, `mi`, `nmi`, `AU`, `ly`, `pc`
- **Mass**: `ug`, `mg`, `g`, `kg`, `t`, `oz`, `lb`, `u` (atomic mass unit / Da)
- **Time**: `ns`, `us`, `ms`, `s`, `min`, `h`, `d`, `wk`, `yr`
- **Angle**: `rad`, `deg`, `grad`, `arcmin`, `arcsec`
- **Energy**: `eV`, `keV`, `MeV`, `J`, `kJ`, `MJ`, `cal`, `kcal`, `Wh`, `kWh`, `BTU`
- **Pressure**: `Pa`, `kPa`, `MPa`, `mbar`, `bar`, `atm`, `mmHg`, `psi`
- **Speed**: `m/s`, `km/h`, `mph`, `ft/s`, `kn`, `c` (speed of light)
- **Power**: `W`, `kW`, `MW`, `hp`, `BTU/h`
- **Frequency**: `Hz`, `kHz`, `MHz`, `GHz`, `THz`, `rpm`
- **Data**: `b` (bit), `B` (byte), `KB`, `MB`, `GB`, `TB`, `KiB`, `MiB`, `GiB`

### 2. Number-Base Converter (Binary, Octal, Decimal, Hexadecimal & Bases 2–36)
- Direct conversions across **Binary (2)**, **Octal (8)**, **Decimal (10)**, **Hexadecimal (16)**, and any custom base from **2 to 36**
- Supports optional prefixes (`0b`, `0o`, `0x`), visual underscore separators (`1011_0110`), and signed values
- **All-Bases Dashboard** showing Decimal, Hexadecimal, Octal, Binary, and 4-bit nibble-grouped Binary simultaneously
- **Two's Complement Inspector** for 8-bit, 16-bit, 32-bit, and 64-bit signed integers
- Overflow-safe 64-bit parsing and manual repeated-division base formatting

## Build & Test

### Using Make
On Windows (MinGW-w64):
```bash
mingw32-make
mingw32-make test
```

On Linux/macOS:
```bash
make
make test
```

### Direct GCC Build
```bash
gcc -std=c11 -Wall -Wextra -Werror -Iinclude convert.c src/base_converter.c src/unit_converter.c src/cli_io.c src/cli_menus.c src/cli_args.c -o convert -lm
```

## Usage

### Interactive Mode
```bash
./convert
```

### Command-Line Mode
```bash
./convert --unit 100 C K
./convert --unit 1 eV J
./convert --base 10110110 bin hex
./convert --base 0x1A3F 16 10
./convert --all-bases 255
./convert --twos -5 8
./convert --list-units energy
```

## Project Structure
- `convert.c` — Main entry point and interactive menu loop
- `include/` — Public headers (`base_converter.h`, `unit_converter.h`, `cli_io.h`, `cli_menus.h`, `cli_args.h`)
- `src/` — Modular implementations for base conversion, scientific units, and CLI handlers
- `tests/` — Unit test runner and test suites (`test_base.c`, `test_unit.c`)
- `Makefile` — Build, test, and clean targets
