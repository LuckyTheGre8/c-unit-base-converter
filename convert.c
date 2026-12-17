#include "cli_args.h"
#include "cli_io.h"
#include "cli_menus.h"

#include <stdbool.h>
#include <stdio.h>

void print_banner(void) {
    printf("+--------------------------------------------------+\n");
    printf("|     SCIENTIFIC UNIT & NUMBER-BASE CONVERTER      |\n");
    printf("|  11 Physical Quantities  |  Bases 2-36 / BIN/HEX |\n");
    printf("+--------------------------------------------------+\n\n");
}

void print_menu(void) {
    printf("+--------------------------------------------------+\n");
    printf("|                    MAIN MENU                     |\n");
    printf("+--------------------------------------------------+\n");
    printf("|  [ 1] Celsius to Fahrenheit                      |\n");
    printf("|  [ 2] Fahrenheit to Celsius                      |\n");
    printf("|  [ 3] Kilometres to Miles                        |\n");
    printf("|  [ 4] Miles to Kilometres                        |\n");
    printf("|  [ 5] Decimal to Binary                          |\n");
    printf("|  [ 6] Decimal to Hexadecimal                     |\n");
    printf("|  [ 7] Binary to Decimal                          |\n");
    printf("|  [ 8] Hexadecimal to Decimal                     |\n");
    printf("|  [ 9] Scientific Unit Converter (All Categories) |\n");
    printf("|  [10] Number-Base Converter (BIN/OCT/DEC/HEX/36) |\n");
    printf("|  [ 0] Exit                                       |\n");
    printf("+--------------------------------------------------+\n");
}

void clear_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        return cli_handle_args(argc, argv);
    }

    print_banner();

    while (true) {
        print_menu();
        int choice = 0;
        cli_read_status_t rst = cli_read_int("Select an option (0-10): ", 0, 10, &choice);
        if (rst == CLI_READ_EOF) {
            printf("\nExiting.\n");
            break;
        }
        if (rst != CLI_READ_OK) {
            printf("Invalid selection. Please enter a number from 0 to 10.\n\n");
            continue;
        }

        if (choice == 0) {
            printf("Goodbye!\n");
            break;
        }

        if (choice >= 1 && choice <= 4) {
            cli_run_quick_unit(choice);
        } else if (choice >= 5 && choice <= 8) {
            cli_run_quick_base(choice);
        } else if (choice == 9) {
            cli_run_scientific_unit_menu();
        } else if (choice == 10) {
            cli_run_number_base_menu();
        }
    }

    return 0;
}
