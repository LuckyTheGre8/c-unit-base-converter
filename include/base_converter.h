#ifndef BASE_CONVERTER_H
#define BASE_CONVERTER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define BASE_MIN 2
#define BASE_MAX 36
#define BASE_BUF_SIZE 128

typedef enum {
    BASE_OK = 0,
    BASE_ERR_NULL_PTR,
    BASE_ERR_INVALID_BASE,
    BASE_ERR_EMPTY_INPUT,
    BASE_ERR_INVALID_DIGIT,
    BASE_ERR_OVERFLOW,
    BASE_ERR_BUFFER_TOO_SMALL,
    BASE_ERR_INVALID_WIDTH
} base_status_t;

typedef struct {
    char bin[BASE_BUF_SIZE];
    char bin_grouped[BASE_BUF_SIZE];
    char oct[BASE_BUF_SIZE];
    char dec[BASE_BUF_SIZE];
    char hex[BASE_BUF_SIZE];
} base_summary_t;

/**
 * Return a human-readable description for a base_status_t code.
 */
const char *base_status_str(base_status_t status);

/**
 * Convert an ASCII digit ('0'-'9', 'A'-'Z', 'a'-'z') to its numeric value [0..35].
 * Returns true on success, false if ch is not a valid base-36 digit.
 */
bool base_char_to_digit(char ch, int *out_digit);

/**
 * Convert a digit value [0..35] to its ASCII character.
 * Returns '?' if digit is out of range.
 */
char base_digit_to_char(int digit, bool uppercase);

/**
 * Parse an unsigned 64-bit integer string in the given base (2..36).
 * Trims leading/trailing whitespace and ignores underscores ('_') used as
 * visual digit separators. Allows optional 0b/0o/0x prefix when matching base.
 */
base_status_t base_parse_u64(const char *input, int base, uint64_t *out_value);

/**
 * Parse a signed 64-bit integer string in the given base (2..36).
 * Supports leading '+' or '-' sign.
 */
base_status_t base_parse_i64(const char *input, int base, int64_t *out_value);

/**
 * Auto-detect base from prefix (0b/0B -> 2, 0o/0O -> 8, 0x/0X -> 16, else 10)
 * and parse an unsigned 64-bit integer.
 */
base_status_t base_parse_auto_u64(const char *input, uint64_t *out_value, int *out_detected_base);

/**
 * Format an unsigned 64-bit integer into the given base (2..36) using
 * manual repeated division and remainders.
 */
base_status_t base_format_u64(uint64_t value, int base, bool uppercase, char *buf, size_t buf_size);

/**
 * Format a signed 64-bit integer into the given base (2..36).
 */
base_status_t base_format_i64(int64_t value, int base, bool uppercase, char *buf, size_t buf_size);

/**
 * Format an unsigned 64-bit integer in binary with space-separated bit groups
 * (e.g., 4-bit nibbles) and optional zero-padding to min_bits (0 = auto align).
 */
base_status_t base_format_binary_grouped(uint64_t value, int min_bits, int group_size,
                                         char *buf, size_t buf_size);

/**
 * Format a signed integer as a fixed-width (8, 16, 32, or 64 bit) two's-complement
 * value in target_base (2, 8, or 16).
 */
base_status_t base_format_twos_complement(int64_t value, int bit_width, int target_base,
                                          bool uppercase, char *buf, size_t buf_size);

/**
 * Convert an input string directly from from_base (2..36) to to_base (2..36).
 * Supports optional leading '+' or '-' sign.
 */
base_status_t base_convert_string(const char *input, int from_base, int to_base,
                                  bool uppercase, char *buf, size_t buf_size);

/**
 * Populate a summary struct with BIN, grouped BIN, OCT, DEC, and HEX strings.
 */
base_status_t base_format_summary(uint64_t value, bool uppercase, base_summary_t *out_summary);

#endif /* BASE_CONVERTER_H */
