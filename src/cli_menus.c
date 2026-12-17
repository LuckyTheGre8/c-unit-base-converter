#include "cli_menus.h"

#include "base_converter.h"
#include "cli_io.h"
#include "unit_converter.h"

#include <stdio.h>

static void print_unit_category_table(unit_category_t cat) {
    size_t count = unit_category_unit_count(cat);
    printf("\n--- %s Units ---\n", unit_category_name(cat));
    for (size_t i = 0; i < count; i++) {
        const unit_def_t *u = unit_get_in_category(cat, i);
        if (u != NULL) {
            printf("  %-8s : %s\n", u->symbol, u->name);
        }
    }
    printf("\n");
}

void cli_print_all_units(void) {
    for (int c = 0; c < UNIT_CAT_COUNT; c++) {
        print_unit_category_table((unit_category_t)c);
    }
}

static void convert_and_print_pair(const char *from_sym, const char *to_sym,
                                   const char *prompt) {
    double val = 0.0;
    cli_read_status_t rst = cli_read_double(prompt, &val);
    if (rst == CLI_READ_EOF) {
        return;
    }
    if (rst != CLI_READ_OK) {
        printf("Error: please enter a valid finite number.\n\n");
        return;
    }

    double result = 0.0;
    const unit_def_t *from_def = NULL;
    const unit_def_t *to_def = NULL;
    unit_status_t ust = unit_convert_by_symbol(val, from_sym, to_sym,
                                               &result, &from_def, &to_def);
    if (ust != UNIT_OK) {
        printf("Error: %s.\n\n", unit_status_str(ust));
        return;
    }

    char in_buf[64];
    char out_buf[64];
    unit_format_value(val, in_buf, sizeof(in_buf));
    unit_format_value(result, out_buf, sizeof(out_buf));
    printf("Result: %s %s = %s %s\n\n",
           in_buf, from_def->symbol, out_buf, to_def->symbol);
}

void cli_run_quick_unit(int choice) {
    switch (choice) {
        case 1:
            convert_and_print_pair("C", "F", "Enter temperature in Celsius (C): ");
            break;
        case 2:
            convert_and_print_pair("F", "C", "Enter temperature in Fahrenheit (F): ");
            break;
        case 3:
            convert_and_print_pair("km", "mi", "Enter distance in Kilometres (km): ");
            break;
        case 4:
            convert_and_print_pair("mi", "km", "Enter distance in Miles (mi): ");
            break;
        default:
            printf("Unknown quick unit option.\n\n");
            break;
    }
}

static void run_category_conversion(unit_category_t cat) {
    print_unit_category_table(cat);

    double val = 0.0;
    cli_read_status_t rst = cli_read_double("Enter numeric value: ", &val);
    if (rst == CLI_READ_EOF) return;
    if (rst != CLI_READ_OK) {
        printf("Error: invalid numeric value.\n\n");
        return;
    }

    char from_tok[64];
    rst = cli_read_token("From unit symbol/name: ", from_tok, sizeof(from_tok));
    if (rst != CLI_READ_OK) {
        printf("Error: invalid unit input.\n\n");
        return;
    }

    const unit_def_t *from_def = unit_lookup(from_tok, (int)cat);
    if (from_def == NULL) {
        printf("Error: '%s' is not a recognized %s unit.\n\n",
               from_tok, unit_category_name(cat));
        return;
    }

    char to_tok[64];
    rst = cli_read_token("To unit symbol/name (or 'all'): ", to_tok, sizeof(to_tok));
    if (rst != CLI_READ_OK) {
        printf("Error: invalid target unit.\n\n");
        return;
    }

    char in_buf[64];
    unit_format_value(val, in_buf, sizeof(in_buf));

    const unit_def_t *all_check = unit_lookup(to_tok, (int)cat);
    if (all_check == NULL &&
        (to_tok[0] == 'a' || to_tok[0] == 'A') &&
        (to_tok[1] == 'l' || to_tok[1] == 'L') &&
        (to_tok[2] == 'l' || to_tok[2] == 'L') &&
        to_tok[3] == '\0') {
        size_t count = unit_category_unit_count(cat);
        printf("\n=== %s %s in all %s units ===\n",
               in_buf, from_def->symbol, unit_category_name(cat));
        for (size_t i = 0; i < count; i++) {
            const unit_def_t *target = unit_get_in_category(cat, i);
            double res = 0.0;
            unit_status_t st = unit_convert_defs(val, from_def, target, &res);
            if (st != UNIT_OK) {
                printf("Error: %s.\n\n", unit_status_str(st));
                return;
            }
            char out_buf[64];
            unit_format_value(res, out_buf, sizeof(out_buf));
            printf("  %-8s (%-22s): %s\n", target->symbol, target->name, out_buf);
        }
        printf("\n");
        return;
    }

    if (all_check == NULL) {
        printf("Error: '%s' is not a recognized %s unit.\n\n",
               to_tok, unit_category_name(cat));
        return;
    }

    double res = 0.0;
    unit_status_t st = unit_convert_defs(val, from_def, all_check, &res);
    if (st != UNIT_OK) {
        printf("Error: %s.\n\n", unit_status_str(st));
        return;
    }

    char out_buf[64];
    unit_format_value(res, out_buf, sizeof(out_buf));
    printf("\nResult: %s %s = %s %s\n\n",
           in_buf, from_def->symbol, out_buf, all_check->symbol);
}

void cli_run_scientific_unit_menu(void) {
    while (true) {
        printf("+------------------------------------------+\n");
        printf("|        SCIENTIFIC UNIT CONVERTER         |\n");
        printf("+------------------------------------------+\n");
        for (int c = 0; c < UNIT_CAT_COUNT; c++) {
            printf("|  [%2d] %-34s |\n", c + 1, unit_category_name((unit_category_t)c));
        }
        printf("|  [99] List All Supported Units           |\n");
        printf("|  [ 0] Back to Main Menu                  |\n");
        printf("+------------------------------------------+\n");

        int choice = 0;
        cli_read_status_t rst = cli_read_int("Select category: ", 0, 99, &choice);
        if (rst == CLI_READ_EOF || choice == 0) {
            return;
        }
        if (rst != CLI_READ_OK) {
            printf("Invalid choice. Please enter a listed number.\n\n");
            continue;
        }
        if (choice == 99) {
            cli_print_all_units();
            continue;
        }
        if (choice >= 1 && choice <= UNIT_CAT_COUNT) {
            run_category_conversion((unit_category_t)(choice - 1));
        } else {
            printf("Invalid category option.\n\n");
        }
    }
}

static const char *base_label(int base) {
    switch (base) {
        case 2:  return "Binary (base 2)";
        case 8:  return "Octal (base 8)";
        case 10: return "Decimal (base 10)";
        case 16: return "Hexadecimal (base 16)";
        default: return "Custom Base";
    }
}

static void print_base_summary_block(uint64_t val) {
    base_summary_t summary;
    base_status_t st = base_format_summary(val, true, &summary);
    if (st != BASE_OK) {
        printf("Error: %s.\n\n", base_status_str(st));
        return;
    }
    printf("\n+--------------------------------------------------+\n");
    printf("|              ALL-BASES CONVERSION                |\n");
    printf("+--------------------------------------------------+\n");
    printf("  Decimal     (10) : %s\n", summary.dec);
    printf("  Hexadecimal (16) : 0x%s\n", summary.hex);
    printf("  Octal       ( 8) : 0o%s\n", summary.oct);
    printf("  Binary      ( 2) : 0b%s\n", summary.bin);
    printf("  Binary (nibbles) : %s\n", summary.bin_grouped);
    printf("+--------------------------------------------------+\n\n");
}

static void convert_and_print_base_pair(int from_base, int to_base, const char *prompt) {
    char input[BASE_BUF_SIZE];
    cli_read_status_t rst = cli_read_token(prompt, input, sizeof(input));
    if (rst == CLI_READ_EOF) return;
    if (rst != CLI_READ_OK) {
        printf("Error: please enter a non-empty number.\n\n");
        return;
    }

    char out[BASE_BUF_SIZE];
    base_status_t bst = base_convert_string(input, from_base, to_base, true, out, sizeof(out));
    if (bst != BASE_OK) {
        printf("Error: %s.\n\n", base_status_str(bst));
        return;
    }

    if (to_base == 2) {
        uint64_t uval = 0;
        if (base_parse_u64(input, from_base, &uval) == BASE_OK) {
            char grouped[BASE_BUF_SIZE];
            if (base_format_binary_grouped(uval, 4, 4, grouped, sizeof(grouped)) == BASE_OK) {
                printf("Result (%s -> %s): %s  [%s]\n\n",
                       base_label(from_base), base_label(to_base), out, grouped);
                return;
            }
        }
    }

    printf("Result (%s -> %s): %s%s\n\n",
           base_label(from_base), base_label(to_base),
           (to_base == 16 && out[0] != '-') ? "0x" : "", out);
}

void cli_run_quick_base(int choice) {
    switch (choice) {
        case 5:
            convert_and_print_base_pair(10, 2, "Enter Decimal integer: ");
            break;
        case 6:
            convert_and_print_base_pair(10, 16, "Enter Decimal integer: ");
            break;
        case 7:
            convert_and_print_base_pair(2, 10, "Enter Binary number (e.g. 10110 or 0b10110): ");
            break;
        case 8:
            convert_and_print_base_pair(16, 10, "Enter Hexadecimal number (e.g. 1A3F or 0x1A3F): ");
            break;
        default:
            printf("Unknown quick base option.\n\n");
            break;
    }
}

static void run_custom_base_conversion(void) {
    int from_base = 10;
    int to_base = 16;

    if (cli_read_int("Source base (2-36): ", BASE_MIN, BASE_MAX, &from_base) != CLI_READ_OK) {
        printf("Error: base must be an integer between 2 and 36.\n\n");
        return;
    }
    if (cli_read_int("Target base (2-36): ", BASE_MIN, BASE_MAX, &to_base) != CLI_READ_OK) {
        printf("Error: base must be an integer between 2 and 36.\n\n");
        return;
    }

    char input[BASE_BUF_SIZE];
    if (cli_read_token("Enter value to convert: ", input, sizeof(input)) != CLI_READ_OK) {
        printf("Error: empty value.\n\n");
        return;
    }

    char out[BASE_BUF_SIZE];
    base_status_t st = base_convert_string(input, from_base, to_base, true, out, sizeof(out));
    if (st != BASE_OK) {
        printf("Error: %s.\n\n", base_status_str(st));
        return;
    }

    printf("\nResult: (%s)_%d = (%s)_%d\n\n", input, from_base, out, to_base);
}

static void run_all_bases_dashboard(void) {
    char input[BASE_BUF_SIZE];
    cli_read_status_t rst = cli_read_token(
        "Enter number (supports 0b/0o/0x prefix, or plain decimal): ",
        input, sizeof(input));
    if (rst != CLI_READ_OK) {
        printf("Error: invalid input.\n\n");
        return;
    }

    uint64_t val = 0;
    int detected_base = 10;
    base_status_t st = base_parse_auto_u64(input, &val, &detected_base);
    if (st != BASE_OK) {
        printf("Error: %s.\n\n", base_status_str(st));
        return;
    }

    printf("Detected input base: %d", detected_base);
    print_base_summary_block(val);
}

static void run_twos_complement_tool(void) {
    char input[BASE_BUF_SIZE];
    if (cli_read_token("Enter signed decimal integer: ", input, sizeof(input)) != CLI_READ_OK) {
        printf("Error: invalid input.\n\n");
        return;
    }

    int64_t val = 0;
    base_status_t st = base_parse_i64(input, 10, &val);
    if (st != BASE_OK) {
        printf("Error: %s.\n\n", base_status_str(st));
        return;
    }

    int width = 8;
    if (cli_read_int("Bit width (8, 16, 32, or 64): ", 8, 64, &width) != CLI_READ_OK) {
        printf("Error: invalid bit width.\n\n");
        return;
    }

    char bin[BASE_BUF_SIZE];
    char hex[BASE_BUF_SIZE];
    st = base_format_twos_complement(val, width, 2, true, bin, sizeof(bin));
    if (st != BASE_OK) {
        printf("Error: %s.\n\n", base_status_str(st));
        return;
    }
    st = base_format_twos_complement(val, width, 16, true, hex, sizeof(hex));
    if (st != BASE_OK) {
        printf("Error: %s.\n\n", base_status_str(st));
        return;
    }

    printf("\nTwo's Complement (%d-bit) for %lld:\n", width, (long long)val);
    printf("  BIN : %s\n", bin);
    printf("  HEX : 0x%s\n\n", hex);
}

void cli_run_number_base_menu(void) {
    while (true) {
        printf("+------------------------------------------+\n");
        printf("|          NUMBER-BASE CONVERTER           |\n");
        printf("+------------------------------------------+\n");
        printf("|  [1] Binary  <-> Hex / Oct / Dec (Any)   |\n");
        printf("|  [2] All-Bases Dashboard (BIN/OCT/DEC/HX)|\n");
        printf("|  [3] Binary  -> Hexadecimal              |\n");
        printf("|  [4] Hexadecimal -> Binary               |\n");
        printf("|  [5] Octal   -> Binary / Hex / Decimal   |\n");
        printf("|  [6] Two's Complement (8/16/32/64-bit)   |\n");
        printf("|  [0] Back to Main Menu                   |\n");
        printf("+------------------------------------------+\n");

        int choice = 0;
        cli_read_status_t rst = cli_read_int("Select option: ", 0, 6, &choice);
        if (rst == CLI_READ_EOF || choice == 0) {
            return;
        }
        if (rst != CLI_READ_OK) {
            printf("Invalid choice. Please enter 0-6.\n\n");
            continue;
        }

        switch (choice) {
            case 1:
                run_custom_base_conversion();
                break;
            case 2:
                run_all_bases_dashboard();
                break;
            case 3:
                convert_and_print_base_pair(2, 16, "Enter Binary number: ");
                break;
            case 4:
                convert_and_print_base_pair(16, 2, "Enter Hexadecimal number: ");
                break;
            case 5: {
                char oct_in[BASE_BUF_SIZE];
                if (cli_read_token("Enter Octal number: ", oct_in, sizeof(oct_in)) != CLI_READ_OK) {
                    printf("Error: empty input.\n\n");
                    break;
                }
                uint64_t val = 0;
                base_status_t st = base_parse_u64(oct_in, 8, &val);
                if (st != BASE_OK) {
                    printf("Error: %s.\n\n", base_status_str(st));
                } else {
                    print_base_summary_block(val);
                }
                break;
            }
            case 6:
                run_twos_complement_tool();
                break;
            default:
                break;
        }
    }
}
