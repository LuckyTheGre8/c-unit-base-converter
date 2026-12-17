#ifndef CLI_MENUS_H
#define CLI_MENUS_H

#include <stdbool.h>

/**
 * Run one of the classic quick unit conversions [1..4]:
 *   1: Celsius -> Fahrenheit
 *   2: Fahrenheit -> Celsius
 *   3: Kilometres -> Miles
 *   4: Miles -> Kilometres
 */
void cli_run_quick_unit(int choice);

/**
 * Run the interactive Scientific Unit Converter submenu (all 11 categories).
 */
void cli_run_scientific_unit_menu(void);

/**
 * Print all supported scientific unit categories and symbols.
 */
void cli_print_all_units(void);

/**
 * Run one of the classic quick number-base conversions [5..8]:
 *   5: Decimal -> Binary
 *   6: Decimal -> Hexadecimal
 *   7: Binary -> Decimal
 *   8: Hexadecimal -> Decimal
 */
void cli_run_quick_base(int choice);

/**
 * Run the interactive Number-Base Converter submenu (BIN/OCT/DEC/HEX,
 * arbitrary base 2..36, all-base dashboard, and two's-complement view).
 */
void cli_run_number_base_menu(void);

#endif /* CLI_MENUS_H */
