#include "base_converter.h"

#include <ctype.h>
#include <limits.h>
#include <string.h>

static bool is_valid_base(int base) {
    return base >= BASE_MIN && base <= BASE_MAX;
}

static const char *skip_leading_ws(const char *s) {
    while (*s != '\0' && isspace((unsigned char)*s)) {
        s++;
    }
    return s;
}

static bool has_only_trailing_ws(const char *s) {
    while (*s != '\0') {
        if (!isspace((unsigned char)*s)) {
            return false;
        }
        s++;
    }
    return true;
}

static const char *strip_base_prefix(const char *s, int base) {
    if (s[0] == '0' && s[1] != '\0') {
        char p = (char)tolower((unsigned char)s[1]);
        if ((base == 2 && p == 'b') ||
            (base == 8 && p == 'o') ||
            (base == 16 && p == 'x')) {
            return s + 2;
        }
    }
    return s;
}

const char *base_status_str(base_status_t status) {
    switch (status) {
        case BASE_OK:
            return "OK";
        case BASE_ERR_NULL_PTR:
            return "Null pointer provided";
        case BASE_ERR_INVALID_BASE:
            return "Base must be between 2 and 36";
        case BASE_ERR_EMPTY_INPUT:
            return "Input string is empty";
        case BASE_ERR_INVALID_DIGIT:
            return "Input contains an invalid digit for the specified base";
        case BASE_ERR_OVERFLOW:
            return "Value exceeds 64-bit integer range";
        case BASE_ERR_BUFFER_TOO_SMALL:
            return "Output buffer is too small";
        case BASE_ERR_INVALID_WIDTH:
            return "Bit width must be 8, 16, 32, or 64";
        default:
            return "Unknown base conversion error";
    }
}

bool base_char_to_digit(char ch, int *out_digit) {
    if (out_digit == NULL) {
        return false;
    }
    if (ch >= '0' && ch <= '9') {
        *out_digit = ch - '0';
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        *out_digit = 10 + (ch - 'A');
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        *out_digit = 10 + (ch - 'a');
        return true;
    }
    return false;
}

char base_digit_to_char(int digit, bool uppercase) {
    if (digit < 0 || digit >= BASE_MAX) {
        return '?';
    }
    if (digit < 10) {
        return (char)('0' + digit);
    }
    return (char)((uppercase ? 'A' : 'a') + (digit - 10));
}

base_status_t base_parse_u64(const char *input, int base, uint64_t *out_value) {
    if (input == NULL || out_value == NULL) {
        return BASE_ERR_NULL_PTR;
    }
    if (!is_valid_base(base)) {
        return BASE_ERR_INVALID_BASE;
    }

    const char *p = skip_leading_ws(input);
    if (*p == '+') {
        p++;
    } else if (*p == '-') {
        return BASE_ERR_INVALID_DIGIT;
    }

    p = strip_base_prefix(p, base);
    if (*p == '\0' || isspace((unsigned char)*p)) {
        return BASE_ERR_EMPTY_INPUT;
    }

    uint64_t acc = 0;
    uint64_t ubase = (uint64_t)base;
    bool saw_digit = false;

    while (*p != '\0' && !isspace((unsigned char)*p)) {
        if (*p == '_') {
            p++;
            continue;
        }
        int digit = 0;
        if (!base_char_to_digit(*p, &digit) || digit >= base) {
            return BASE_ERR_INVALID_DIGIT;
        }
        saw_digit = true;
        uint64_t udigit = (uint64_t)digit;
        if (acc > (UINT64_MAX - udigit) / ubase) {
            return BASE_ERR_OVERFLOW;
        }
        acc = acc * ubase + udigit;
        p++;
    }

    if (!saw_digit) {
        return BASE_ERR_EMPTY_INPUT;
    }
    if (!has_only_trailing_ws(p)) {
        return BASE_ERR_INVALID_DIGIT;
    }

    *out_value = acc;
    return BASE_OK;
}

base_status_t base_parse_i64(const char *input, int base, int64_t *out_value) {
    if (input == NULL || out_value == NULL) {
        return BASE_ERR_NULL_PTR;
    }
    if (!is_valid_base(base)) {
        return BASE_ERR_INVALID_BASE;
    }

    const char *p = skip_leading_ws(input);
    bool negative = false;
    if (*p == '-') {
        negative = true;
        p++;
    } else if (*p == '+') {
        p++;
    }

    uint64_t mag = 0;
    base_status_t st = base_parse_u64(p, base, &mag);
    if (st != BASE_OK) {
        return st;
    }

    if (!negative) {
        if (mag > (uint64_t)INT64_MAX) {
            return BASE_ERR_OVERFLOW;
        }
        *out_value = (int64_t)mag;
    } else {
        uint64_t max_neg_mag = (uint64_t)INT64_MAX + 1ULL;
        if (mag > max_neg_mag) {
            return BASE_ERR_OVERFLOW;
        }
        if (mag == max_neg_mag) {
            *out_value = INT64_MIN;
        } else {
            *out_value = -(int64_t)mag;
        }
    }
    return BASE_OK;
}

base_status_t base_parse_auto_u64(const char *input, uint64_t *out_value, int *out_detected_base) {
    if (input == NULL || out_value == NULL) {
        return BASE_ERR_NULL_PTR;
    }

    const char *p = skip_leading_ws(input);
    if (*p == '+') {
        p++;
    }

    int detected = 10;
    if (p[0] == '0' && p[1] != '\0') {
        char prefix = (char)tolower((unsigned char)p[1]);
        if (prefix == 'b') {
            detected = 2;
        } else if (prefix == 'o') {
            detected = 8;
        } else if (prefix == 'x') {
            detected = 16;
        }
    }

    if (out_detected_base != NULL) {
        *out_detected_base = detected;
    }
    return base_parse_u64(input, detected, out_value);
}

base_status_t base_format_u64(uint64_t value, int base, bool uppercase, char *buf, size_t buf_size) {
    if (buf == NULL) {
        return BASE_ERR_NULL_PTR;
    }
    if (!is_valid_base(base)) {
        return BASE_ERR_INVALID_BASE;
    }
    if (buf_size < 2) {
        return BASE_ERR_BUFFER_TOO_SMALL;
    }

    if (value == 0) {
        buf[0] = '0';
        buf[1] = '\0';
        return BASE_OK;
    }

    char tmp[72];
    size_t len = 0;
    uint64_t ubase = (uint64_t)base;

    while (value > 0) {
        int rem = (int)(value % ubase);
        tmp[len++] = base_digit_to_char(rem, uppercase);
        value /= ubase;
    }

    if (len + 1 > buf_size) {
        return BASE_ERR_BUFFER_TOO_SMALL;
    }

    for (size_t i = 0; i < len; i++) {
        buf[i] = tmp[len - 1 - i];
    }
    buf[len] = '\0';
    return BASE_OK;
}

base_status_t base_format_i64(int64_t value, int base, bool uppercase, char *buf, size_t buf_size) {
    if (buf == NULL) {
        return BASE_ERR_NULL_PTR;
    }
    if (!is_valid_base(base)) {
        return BASE_ERR_INVALID_BASE;
    }
    if (buf_size < 2) {
        return BASE_ERR_BUFFER_TOO_SMALL;
    }

    if (value >= 0) {
        return base_format_u64((uint64_t)value, base, uppercase, buf, buf_size);
    }

    uint64_t mag = (value == INT64_MIN)
        ? ((uint64_t)INT64_MAX + 1ULL)
        : (uint64_t)(-value);

    buf[0] = '-';
    return base_format_u64(mag, base, uppercase, buf + 1, buf_size - 1);
}

base_status_t base_convert_string(const char *input, int from_base, int to_base,
                                  bool uppercase, char *buf, size_t buf_size) {
    if (input == NULL || buf == NULL) {
        return BASE_ERR_NULL_PTR;
    }
    if (!is_valid_base(from_base) || !is_valid_base(to_base)) {
        return BASE_ERR_INVALID_BASE;
    }
    if (buf_size < 2) {
        return BASE_ERR_BUFFER_TOO_SMALL;
    }

    const char *p = skip_leading_ws(input);
    bool negative = false;
    if (*p == '-') {
        negative = true;
        p++;
    } else if (*p == '+') {
        p++;
    }

    uint64_t mag = 0;
    base_status_t st = base_parse_u64(p, from_base, &mag);
    if (st != BASE_OK) {
        return st;
    }

    if (negative && mag > 0) {
        buf[0] = '-';
        return base_format_u64(mag, to_base, uppercase, buf + 1, buf_size - 1);
    }
    return base_format_u64(mag, to_base, uppercase, buf, buf_size);
}
