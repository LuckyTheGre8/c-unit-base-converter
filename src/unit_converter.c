#include "unit_converter.h"

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static const unit_def_t g_units[] = {
    /* Temperature (base unit: Kelvin) */
    {UNIT_CAT_TEMPERATURE, "C", "Celsius", "celsius|degc|c", 1.0, 273.15},
    {UNIT_CAT_TEMPERATURE, "F", "Fahrenheit", "fahrenheit|degf|f", 5.0 / 9.0, 459.67 * (5.0 / 9.0)},
    {UNIT_CAT_TEMPERATURE, "K", "Kelvin", "kelvin|k", 1.0, 0.0},
    {UNIT_CAT_TEMPERATURE, "R", "Rankine", "rankine|degr|r", 5.0 / 9.0, 0.0},

    /* Length (base unit: meter) */
    {UNIT_CAT_LENGTH, "nm", "Nanometer", "nanometer|nanometers|nanometre", 1e-9, 0.0},
    {UNIT_CAT_LENGTH, "um", "Micrometer", "micrometer|micrometers|micron", 1e-6, 0.0},
    {UNIT_CAT_LENGTH, "mm", "Millimeter", "millimeter|millimeters|millimetre", 1e-3, 0.0},
    {UNIT_CAT_LENGTH, "cm", "Centimeter", "centimeter|centimeters|centimetre", 1e-2, 0.0},
    {UNIT_CAT_LENGTH, "m", "Meter", "meter|meters|metre|metres", 1.0, 0.0},
    {UNIT_CAT_LENGTH, "km", "Kilometer", "kilometer|kilometers|kilometre|kilometres", 1e3, 0.0},
    {UNIT_CAT_LENGTH, "in", "Inch", "inch|inches", 0.0254, 0.0},
    {UNIT_CAT_LENGTH, "ft", "Foot", "foot|feet", 0.3048, 0.0},
    {UNIT_CAT_LENGTH, "yd", "Yard", "yard|yards", 0.9144, 0.0},
    {UNIT_CAT_LENGTH, "mi", "Mile", "mile|miles", 1609.344, 0.0},
    {UNIT_CAT_LENGTH, "nmi", "Nautical Mile", "nautical_mile|nauticalmile", 1852.0, 0.0},
    {UNIT_CAT_LENGTH, "AU", "Astronomical Unit", "au|astronomical_unit", 149597870700.0, 0.0},
    {UNIT_CAT_LENGTH, "ly", "Light-Year", "lightyear|light_year|light-year", 9.4607304725808e15, 0.0},
    {UNIT_CAT_LENGTH, "pc", "Parsec", "parsec|parsecs", 3.0856775814913673e16, 0.0},

    /* Mass (base unit: kilogram) */
    {UNIT_CAT_MASS, "ug", "Microgram", "microgram|micrograms", 1e-9, 0.0},
    {UNIT_CAT_MASS, "mg", "Milligram", "milligram|milligrams", 1e-6, 0.0},
    {UNIT_CAT_MASS, "g", "Gram", "gram|grams", 1e-3, 0.0},
    {UNIT_CAT_MASS, "kg", "Kilogram", "kilogram|kilograms", 1.0, 0.0},
    {UNIT_CAT_MASS, "t", "Metric Tonne", "tonne|tonnes|metric_ton", 1e3, 0.0},
    {UNIT_CAT_MASS, "oz", "Ounce", "ounce|ounces", 0.028349523125, 0.0},
    {UNIT_CAT_MASS, "lb", "Pound", "pound|pounds|lbs", 0.45359237, 0.0},
    {UNIT_CAT_MASS, "u", "Atomic Mass Unit", "amu|dalton|da", 1.66053906660e-27, 0.0},

    /* Time (base unit: second) */
    {UNIT_CAT_TIME, "ns", "Nanosecond", "nanosecond|nanoseconds", 1e-9, 0.0},
    {UNIT_CAT_TIME, "us", "Microsecond", "microsecond|microseconds", 1e-6, 0.0},
    {UNIT_CAT_TIME, "ms", "Millisecond", "millisecond|milliseconds", 1e-3, 0.0},
    {UNIT_CAT_TIME, "s", "Second", "sec|second|seconds", 1.0, 0.0},
    {UNIT_CAT_TIME, "min", "Minute", "minute|minutes|mins", 60.0, 0.0},
    {UNIT_CAT_TIME, "h", "Hour", "hr|hour|hours", 3600.0, 0.0},
    {UNIT_CAT_TIME, "d", "Day", "day|days", 86400.0, 0.0},
    {UNIT_CAT_TIME, "wk", "Week", "week|weeks", 604800.0, 0.0},
    {UNIT_CAT_TIME, "yr", "Julian Year", "year|years", 31557600.0, 0.0},

    /* Angle (base unit: radian) */
    {UNIT_CAT_ANGLE, "rad", "Radian", "radian|radians", 1.0, 0.0},
    {UNIT_CAT_ANGLE, "deg", "Degree", "degree|degrees", M_PI / 180.0, 0.0},
    {UNIT_CAT_ANGLE, "grad", "Gradian", "gradian|gradians|gon", M_PI / 200.0, 0.0},
    {UNIT_CAT_ANGLE, "arcmin", "Arcminute", "arcminute|arcminutes|moa", M_PI / 10800.0, 0.0},
    {UNIT_CAT_ANGLE, "arcsec", "Arcsecond", "arcsecond|arcseconds", M_PI / 648000.0, 0.0},
};

static const size_t g_unit_count = sizeof(g_units) / sizeof(g_units[0]);

const char *unit_status_str(unit_status_t status) {
    switch (status) {
        case UNIT_OK:
            return "OK";
        case UNIT_ERR_NULL_PTR:
            return "Null pointer provided";
        case UNIT_ERR_UNKNOWN_UNIT:
            return "Unknown unit symbol or name";
        case UNIT_ERR_CATEGORY_MISMATCH:
            return "Cannot convert between different physical quantities";
        case UNIT_ERR_INVALID_CATEGORY:
            return "Invalid unit category";
        case UNIT_ERR_INVALID_VALUE:
            return "Input value must be a finite number";
        case UNIT_ERR_BELOW_ABSOLUTE_ZERO:
            return "Temperature cannot be below absolute zero (0 K)";
        default:
            return "Unknown unit conversion error";
    }
}

const char *unit_category_name(unit_category_t category) {
    switch (category) {
        case UNIT_CAT_TEMPERATURE: return "Temperature";
        case UNIT_CAT_LENGTH:      return "Length";
        case UNIT_CAT_MASS:        return "Mass";
        case UNIT_CAT_TIME:        return "Time";
        case UNIT_CAT_ANGLE:       return "Angle";
        case UNIT_CAT_ENERGY:      return "Energy";
        case UNIT_CAT_PRESSURE:    return "Pressure";
        case UNIT_CAT_SPEED:       return "Speed";
        case UNIT_CAT_POWER:       return "Power";
        case UNIT_CAT_FREQUENCY:   return "Frequency";
        case UNIT_CAT_DATA:        return "Data";
        default:                   return "Unknown";
    }
}

size_t unit_total_count(void) {
    return g_unit_count;
}

const unit_def_t *unit_get_by_index(size_t index) {
    if (index >= g_unit_count) {
        return NULL;
    }
    return &g_units[index];
}

unit_status_t unit_convert_defs(double value, const unit_def_t *from, const unit_def_t *to,
                                double *out_result) {
    if (from == NULL || to == NULL || out_result == NULL) {
        return UNIT_ERR_NULL_PTR;
    }
    if (!isfinite(value)) {
        return UNIT_ERR_INVALID_VALUE;
    }
    if (from->category != to->category) {
        return UNIT_ERR_CATEGORY_MISMATCH;
    }

    double base_val = value * from->to_base_scale + from->to_base_offset;
    if (from->category == UNIT_CAT_TEMPERATURE) {
        if (base_val < -1e-9) {
            return UNIT_ERR_BELOW_ABSOLUTE_ZERO;
        }
        if (base_val < 0.0) {
            base_val = 0.0;
        }
    }

    if (from == to) {
        *out_result = value;
        return UNIT_OK;
    }

    double result = (base_val - to->to_base_offset) / to->to_base_scale;
    if (fabs(result) < 1e-15 && value != 0.0 && to->to_base_offset != 0.0) {
        /* Normalize negative zero at exact freezing/offset boundaries */
        result = 0.0;
    }
    *out_result = result;
    return UNIT_OK;
}
