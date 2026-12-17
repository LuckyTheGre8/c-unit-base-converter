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
