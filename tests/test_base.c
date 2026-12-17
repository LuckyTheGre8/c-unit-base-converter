#include "test_harness.h"

#include "base_converter.h"

#include <limits.h>

static void test_decimal_binary_hex_octal(void) {
    char out[BASE_BUF_SIZE];

    ASSERT_EQ_INT(BASE_OK, base_convert_string("0", 10, 2, true, out, sizeof(out)));
    ASSERT_EQ_STR("0", out);

    ASSERT_EQ_INT(BASE_OK, base_convert_string("255", 10, 2, true, out, sizeof(out)));
    ASSERT_EQ_STR("11111111", out);

    ASSERT_EQ_INT(BASE_OK, base_convert_string("255", 10, 16, true, out, sizeof(out)));
    ASSERT_EQ_STR("FF", out);

    ASSERT_EQ_INT(BASE_OK, base_convert_string("255", 10, 8, true, out, sizeof(out)));
    ASSERT_EQ_STR("377", out);

    ASSERT_EQ_INT(BASE_OK, base_convert_string("0b1011_0110", 2, 16, true, out, sizeof(out)));
    ASSERT_EQ_STR("B6", out);

    ASSERT_EQ_INT(BASE_OK, base_convert_string("0x1a3f", 16, 10, true, out, sizeof(out)));
    ASSERT_EQ_STR("6719", out);

    ASSERT_EQ_INT(BASE_OK, base_convert_string("0o755", 8, 2, true, out, sizeof(out)));
    ASSERT_EQ_STR("111101101", out);
}

static void test_arbitrary_bases_and_signed(void) {
    char out[BASE_BUF_SIZE];

    ASSERT_EQ_INT(BASE_OK, base_convert_string("Z", 36, 10, true, out, sizeof(out)));
    ASSERT_EQ_STR("35", out);

    ASSERT_EQ_INT(BASE_OK, base_convert_string("123456", 10, 36, true, out, sizeof(out)));
    ASSERT_EQ_STR("2N9C", out);

    ASSERT_EQ_INT(BASE_OK, base_convert_string("-42", 10, 2, true, out, sizeof(out)));
    ASSERT_EQ_STR("-101010", out);

    ASSERT_EQ_INT(BASE_OK, base_convert_string("-255", 10, 16, false, out, sizeof(out)));
    ASSERT_EQ_STR("-ff", out);

    ASSERT_EQ_INT(BASE_OK, base_convert_string("-0", 10, 16, true, out, sizeof(out)));
    ASSERT_EQ_STR("0", out);
}

static void test_64bit_limits_and_errors(void) {
    uint64_t uval = 0;
    char out[BASE_BUF_SIZE];

    ASSERT_EQ_INT(BASE_OK, base_parse_u64("FFFFFFFFFFFFFFFF", 16, &uval));
    ASSERT_EQ_U64(UINT64_MAX, uval);

    ASSERT_EQ_INT(BASE_OK, base_format_u64(UINT64_MAX, 10, true, out, sizeof(out)));
    ASSERT_EQ_STR("18446744073709551615", out);

    ASSERT_EQ_INT(BASE_ERR_OVERFLOW, base_parse_u64("18446744073709551616", 10, &uval));
    ASSERT_EQ_INT(BASE_ERR_INVALID_DIGIT, base_parse_u64("102", 2, &uval));
    ASSERT_EQ_INT(BASE_ERR_INVALID_DIGIT, base_parse_u64("89", 8, &uval));
    ASSERT_EQ_INT(BASE_ERR_INVALID_BASE, base_parse_u64("10", 1, &uval));
    ASSERT_EQ_INT(BASE_ERR_INVALID_BASE, base_parse_u64("10", 37, &uval));
    ASSERT_EQ_INT(BASE_ERR_EMPTY_INPUT, base_parse_u64("   ", 10, &uval));

    int64_t ival = 0;
    ASSERT_EQ_INT(BASE_OK, base_parse_i64("-9223372036854775808", 10, &ival));
    ASSERT_EQ_INT(INT64_MIN, ival);
    ASSERT_EQ_INT(BASE_OK, base_format_i64(INT64_MIN, 16, true, out, sizeof(out)));
    ASSERT_EQ_STR("-8000000000000000", out);
}

static void test_grouped_binary_and_twos_complement(void) {
    char out[BASE_BUF_SIZE];

    ASSERT_EQ_INT(BASE_OK, base_format_binary_grouped(0, 4, 4, out, sizeof(out)));
    ASSERT_EQ_STR("0000", out);

    ASSERT_EQ_INT(BASE_OK, base_format_binary_grouped(0xB6, 4, 4, out, sizeof(out)));
    ASSERT_EQ_STR("1011 0110", out);

    ASSERT_EQ_INT(BASE_OK, base_format_twos_complement(-5, 8, 2, true, out, sizeof(out)));
    ASSERT_EQ_STR("11111011", out);

    ASSERT_EQ_INT(BASE_OK, base_format_twos_complement(-5, 8, 16, true, out, sizeof(out)));
    ASSERT_EQ_STR("FB", out);

    ASSERT_EQ_INT(BASE_OK, base_format_twos_complement(-1, 16, 16, true, out, sizeof(out)));
    ASSERT_EQ_STR("FFFF", out);

    ASSERT_EQ_INT(BASE_ERR_OVERFLOW, base_format_twos_complement(128, 8, 2, true, out, sizeof(out)));
    ASSERT_EQ_INT(BASE_ERR_INVALID_WIDTH, base_format_twos_complement(1, 12, 2, true, out, sizeof(out)));

    base_summary_t summary;
    ASSERT_EQ_INT(BASE_OK, base_format_summary(42, true, &summary));
    ASSERT_EQ_STR("42", summary.dec);
    ASSERT_EQ_STR("2A", summary.hex);
    ASSERT_EQ_STR("52", summary.oct);
    ASSERT_EQ_STR("101010", summary.bin);
    ASSERT_EQ_STR("0010 1010", summary.bin_grouped);
}

static void test_auto_prefix_detection(void) {
    uint64_t val = 0;
    int detected = 0;

    ASSERT_EQ_INT(BASE_OK, base_parse_auto_u64("0b1101", &val, &detected));
    ASSERT_EQ_INT(2, detected);
    ASSERT_EQ_U64(13, val);

    ASSERT_EQ_INT(BASE_OK, base_parse_auto_u64("0o77", &val, &detected));
    ASSERT_EQ_INT(8, detected);
    ASSERT_EQ_U64(63, val);

    ASSERT_EQ_INT(BASE_OK, base_parse_auto_u64("0xDEAD", &val, &detected));
    ASSERT_EQ_INT(16, detected);
    ASSERT_EQ_U64(0xDEAD, val);

    ASSERT_EQ_INT(BASE_OK, base_parse_auto_u64("9876", &val, &detected));
    ASSERT_EQ_INT(10, detected);
    ASSERT_EQ_U64(9876, val);
}

void run_base_tests(void) {
    test_decimal_binary_hex_octal();
    test_arbitrary_bases_and_signed();
    test_64bit_limits_and_errors();
    test_grouped_binary_and_twos_complement();
    test_auto_prefix_detection();
}
