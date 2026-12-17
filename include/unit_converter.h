#ifndef UNIT_CONVERTER_H
#define UNIT_CONVERTER_H

#include <stdbool.h>
#include <stddef.h>

typedef enum {
    UNIT_CAT_TEMPERATURE = 0,
    UNIT_CAT_LENGTH,
    UNIT_CAT_MASS,
    UNIT_CAT_TIME,
    UNIT_CAT_ANGLE,
    UNIT_CAT_ENERGY,
    UNIT_CAT_PRESSURE,
    UNIT_CAT_SPEED,
    UNIT_CAT_POWER,
    UNIT_CAT_FREQUENCY,
    UNIT_CAT_DATA,
    UNIT_CAT_COUNT
} unit_category_t;

typedef enum {
    UNIT_OK = 0,
    UNIT_ERR_NULL_PTR,
    UNIT_ERR_UNKNOWN_UNIT,
    UNIT_ERR_CATEGORY_MISMATCH,
    UNIT_ERR_INVALID_CATEGORY,
    UNIT_ERR_INVALID_VALUE,
    UNIT_ERR_BELOW_ABSOLUTE_ZERO
} unit_status_t;

typedef struct {
    unit_category_t category;
    const char *symbol;
    const char *name;
    const char *aliases; /* pipe-delimited, e.g. "celsius|degc" */
    double to_base_scale;
    double to_base_offset;
} unit_def_t;

/**
 * Return a human-readable error message for a unit_status_t code.
 */
const char *unit_status_str(unit_status_t status);

/**
 * Return the display name of a unit category.
 */
const char *unit_category_name(unit_category_t category);

/**
 * Find a category by name or short alias (case-insensitive).
 */
bool unit_find_category(const char *name, unit_category_t *out_category);

/**
 * Return the total number of registered units, or units in a specific category.
 */
size_t unit_total_count(void);
size_t unit_category_unit_count(unit_category_t category);

/**
 * Retrieve the N-th unit definition globally or within a category (NULL if out of range).
 */
const unit_def_t *unit_get_by_index(size_t index);
const unit_def_t *unit_get_in_category(unit_category_t category, size_t index);

/**
 * Find a unit by symbol, name, or alias. Exact symbol match is checked first,
 * followed by case-insensitive symbol/name/alias match.
 * If category_hint >= 0 and < UNIT_CAT_COUNT, restrict search to that category.
 */
const unit_def_t *unit_lookup(const char *token, int category_hint);

/**
 * Convert a value between two unit definitions.
 */
unit_status_t unit_convert_defs(double value, const unit_def_t *from, const unit_def_t *to,
                                double *out_result);

/**
 * Convert a value between two unit symbols/names/aliases.
 */
unit_status_t unit_convert_by_symbol(double value, const char *from_sym, const char *to_sym,
                                     double *out_result,
                                     const unit_def_t **out_from_def,
                                     const unit_def_t **out_to_def);

/**
 * Format a floating-point value cleanly for scientific or standard display.
 */
void unit_format_value(double value, char *buf, size_t buf_size);

#endif /* UNIT_CONVERTER_H */
