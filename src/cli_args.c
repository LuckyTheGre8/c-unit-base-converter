#include "cli_args.h"

#include "base_converter.h"
#include "cli_menus.h"
#include "unit_converter.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define APP_VERSION "2.0.0"

static int ascii_eq_ci(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

static bool parse_base_spec(const char *spec, int *out_base) {
    if (spec == NULL || out_base == NULL) {
        return false;
    }
    if (ascii_eq_ci(spec, "bin") || ascii_eq_ci(spec, "binary")) {
        *out_base = 2;
        return true;
    }
    if (ascii_eq_ci(spec, "oct") || ascii_eq_ci(spec, "octal")) {
        *out_base = 8;
        return true;
    }
    if (ascii_eq_ci(spec, "dec") || ascii_eq_ci(spec, "decimal")) {
        *out_base = 10;
        return true;
    }
    if (ascii_eq_ci(spec, "hex") || ascii_eq_ci(spec, "hexadecimal")) {
        *out_base = 16;
        return true;
    }

    char *end = NULL;
    errno = 0;
    long v = strtol(spec, &end, 10);
    if (errno != 0 || end == spec || *end != '\0') {
        return false;
    }
    if (v < BASE_MIN || v > BASE_MAX) {
        return false;
    }
    *out_base = (int)v;
    return true;
}

static void print_usage(const char *prog) {
    printf("Scientific Unit & Number-Base Converter v%s\n\n", APP_VERSION);
    printf("Usage:\n");
    printf("  %s                                  Launch interactive menu\n", prog);
    printf("  %s --unit <val> <from> <to>         Convert scientific units\n", prog);
    printf("  %s --base <val> <from> <to>         Convert number bases (2-36, bin/oct/dec/hex)\n", prog);
    printf("  %s --all-bases <val> [from_base]    Show BIN, OCT, DEC, HEX summary\n", prog);
    printf("  %s --twos <dec_val> <8|16|32|64>    Show two's-complement BIN and HEX\n", prog);
    printf("  %s --list-units [category]          List supported scientific units\n", prog);
    printf("  %s --help | --version               Show help or version\n\n", prog);
    printf("Examples:\n");
    printf("  %s --unit 100 C K\n", prog);
    printf("  %s --unit 1 eV J\n", prog);
    printf("  %s --base 10110110 bin hex\n", prog);
    printf("  %s --base 0xFF 16 10\n", prog);
    printf("  %s --all-bases 255\n", prog);
}

static int cmd_unit(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s --unit <value> <from_unit> <to_unit>\n", argv[0]);
        return 1;
    }

    char *end = NULL;
    errno = 0;
    double val = strtod(argv[2], &end);
    if (errno != 0 || end == argv[2] || *end != '\0' || !isfinite(val)) {
        fprintf(stderr, "Error: invalid numeric value '%s'.\n", argv[2]);
        return 1;
    }

    double res = 0.0;
    const unit_def_t *from_def = NULL;
    const unit_def_t *to_def = NULL;
    unit_status_t st = unit_convert_by_symbol(val, argv[3], argv[4], &res, &from_def, &to_def);
    if (st != UNIT_OK) {
        fprintf(stderr, "Error: %s.\n", unit_status_str(st));
        return 1;
    }

    char in_buf[64];
    char out_buf[64];
    unit_format_value(val, in_buf, sizeof(in_buf));
    unit_format_value(res, out_buf, sizeof(out_buf));
    printf("%s %s = %s %s\n", in_buf, from_def->symbol, out_buf, to_def->symbol);
    return 0;
}

static int cmd_base(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s --base <value> <from_base> <to_base>\n", argv[0]);
        return 1;
    }

    int from_base = 0;
    int to_base = 0;
    if (!parse_base_spec(argv[3], &from_base) || !parse_base_spec(argv[4], &to_base)) {
        fprintf(stderr, "Error: bases must be 2-36 or one of bin, oct, dec, hex.\n");
        return 1;
    }

    char out[BASE_BUF_SIZE];
    base_status_t st = base_convert_string(argv[2], from_base, to_base, true, out, sizeof(out));
    if (st != BASE_OK) {
        fprintf(stderr, "Error: %s.\n", base_status_str(st));
        return 1;
    }

    printf("%s\n", out);
    return 0;
}

static int cmd_all_bases(int argc, char *argv[]) {
    if (argc < 3 || argc > 4) {
        fprintf(stderr, "Usage: %s --all-bases <value> [from_base]\n", argv[0]);
        return 1;
    }

    uint64_t val = 0;
    base_status_t st = BASE_OK;
    if (argc == 4) {
        int from_base = 0;
        if (!parse_base_spec(argv[3], &from_base)) {
            fprintf(stderr, "Error: invalid base '%s'.\n", argv[3]);
            return 1;
        }
        st = base_parse_u64(argv[2], from_base, &val);
    } else {
        st = base_parse_auto_u64(argv[2], &val, NULL);
    }

    if (st != BASE_OK) {
        fprintf(stderr, "Error: %s.\n", base_status_str(st));
        return 1;
    }

    base_summary_t summary;
    st = base_format_summary(val, true, &summary);
    if (st != BASE_OK) {
        fprintf(stderr, "Error: %s.\n", base_status_str(st));
        return 1;
    }

    printf("DEC: %s\nHEX: 0x%s\nOCT: 0o%s\nBIN: 0b%s (%s)\n",
           summary.dec, summary.hex, summary.oct, summary.bin, summary.bin_grouped);
    return 0;
}

static int cmd_twos(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s --twos <signed_decimal> <8|16|32|64>\n", argv[0]);
        return 1;
    }

    int64_t val = 0;
    base_status_t st = base_parse_i64(argv[2], 10, &val);
    if (st != BASE_OK) {
        fprintf(stderr, "Error: %s.\n", base_status_str(st));
        return 1;
    }

    char *end = NULL;
    long width = strtol(argv[3], &end, 10);
    if (end == argv[3] || *end != '\0') {
        fprintf(stderr, "Error: invalid bit width '%s'.\n", argv[3]);
        return 1;
    }

    char bin[BASE_BUF_SIZE];
    char hex[BASE_BUF_SIZE];
    st = base_format_twos_complement(val, (int)width, 2, true, bin, sizeof(bin));
    if (st != BASE_OK) {
        fprintf(stderr, "Error: %s.\n", base_status_str(st));
        return 1;
    }
    st = base_format_twos_complement(val, (int)width, 16, true, hex, sizeof(hex));
    if (st != BASE_OK) {
        fprintf(stderr, "Error: %s.\n", base_status_str(st));
        return 1;
    }

    printf("BIN(%ld): %s\nHEX(%ld): 0x%s\n", width, bin, width, hex);
    return 0;
}

static int cmd_list_units(int argc, char *argv[]) {
    if (argc == 2) {
        cli_print_all_units();
        return 0;
    }
    if (argc == 3) {
        unit_category_t cat;
        if (!unit_find_category(argv[2], &cat)) {
            fprintf(stderr, "Error: unknown category '%s'.\n", argv[2]);
            return 1;
        }
        size_t count = unit_category_unit_count(cat);
        printf("--- %s Units ---\n", unit_category_name(cat));
        for (size_t i = 0; i < count; i++) {
            const unit_def_t *u = unit_get_in_category(cat, i);
            if (u != NULL) {
                printf("  %-8s : %s\n", u->symbol, u->name);
            }
        }
        return 0;
    }
    fprintf(stderr, "Usage: %s --list-units [category]\n", argv[0]);
    return 1;
}

int cli_handle_args(int argc, char *argv[]) {
    if (argc < 2) {
        return 0;
    }
    const char *flag = argv[1];
    if (strcmp(flag, "-h") == 0 || strcmp(flag, "--help") == 0) {
        print_usage(argv[0]);
        return 0;
    }
    if (strcmp(flag, "-v") == 0 || strcmp(flag, "--version") == 0) {
        printf("c-unit-base-converter v%s\n", APP_VERSION);
        return 0;
    }
    if (strcmp(flag, "-u") == 0 || strcmp(flag, "--unit") == 0) {
        return cmd_unit(argc, argv);
    }
    if (strcmp(flag, "-b") == 0 || strcmp(flag, "--base") == 0) {
        return cmd_base(argc, argv);
    }
    if (strcmp(flag, "-a") == 0 || strcmp(flag, "--all-bases") == 0) {
        return cmd_all_bases(argc, argv);
    }
    if (strcmp(flag, "--twos") == 0) {
        return cmd_twos(argc, argv);
    }
    if (strcmp(flag, "--list-units") == 0) {
        return cmd_list_units(argc, argv);
    }

    fprintf(stderr, "Error: unknown option '%s'. Use --help for usage.\n", flag);
    return 1;
}
