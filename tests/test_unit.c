#include "test_harness.h"

#include "unit_converter.h"

static void test_temperature_conversions(void) {
    double res = 0.0;

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(0.0, "C", "F", &res, NULL, NULL));
    ASSERT_NEAR(32.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(100.0, "C", "K", &res, NULL, NULL));
    ASSERT_NEAR(373.15, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(-40.0, "C", "F", &res, NULL, NULL));
    ASSERT_NEAR(-40.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(0.0, "K", "R", &res, NULL, NULL));
    ASSERT_NEAR(0.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(273.15, "K", "C", &res, NULL, NULL));
    ASSERT_NEAR(0.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(-273.15, "C", "K", &res, NULL, NULL));
    ASSERT_NEAR(0.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_ERR_BELOW_ABSOLUTE_ZERO,
                  unit_convert_by_symbol(-274.0, "C", "K", &res, NULL, NULL));
    ASSERT_EQ_INT(UNIT_ERR_BELOW_ABSOLUTE_ZERO,
                  unit_convert_by_symbol(-1.0, "K", "C", &res, NULL, NULL));
}

static void test_length_mass_time_angle(void) {
    double res = 0.0;

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "km", "m", &res, NULL, NULL));
    ASSERT_NEAR(1000.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "mi", "km", &res, NULL, NULL));
    ASSERT_NEAR(1.609344, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "AU", "m", &res, NULL, NULL));
    ASSERT_NEAR(149597870700.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "lb", "kg", &res, NULL, NULL));
    ASSERT_NEAR(0.45359237, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "u", "kg", &res, NULL, NULL));
    ASSERT_NEAR(1.66053906660e-27, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "h", "s", &res, NULL, NULL));
    ASSERT_NEAR(3600.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(180.0, "deg", "rad", &res, NULL, NULL));
    ASSERT_NEAR(3.14159265358979323846, res, 1e-12);
}

static void test_energy_pressure_speed_power_freq_data(void) {
    double res = 0.0;

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "eV", "J", &res, NULL, NULL));
    ASSERT_NEAR(1.602176634e-19, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "kWh", "MJ", &res, NULL, NULL));
    ASSERT_NEAR(3.6, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "atm", "Pa", &res, NULL, NULL));
    ASSERT_NEAR(101325.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "atm", "mmHg", &res, NULL, NULL));
    ASSERT_NEAR(760.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "c", "m/s", &res, NULL, NULL));
    ASSERT_NEAR(299792458.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "hp", "W", &res, NULL, NULL));
    ASSERT_NEAR(745.6998715822702, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(2.4, "GHz", "MHz", &res, NULL, NULL));
    ASSERT_NEAR(2400.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "B", "b", &res, NULL, NULL));
    ASSERT_NEAR(8.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1.0, "KiB", "B", &res, NULL, NULL));
    ASSERT_NEAR(1024.0, res, 1e-12);
}

static void test_aliases_disambiguation_and_errors(void) {
    double res = 0.0;

    /* Disambiguate lowercase 'c' as Celsius when paired with 'F', and as speed of light with 'm/s' */
    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(100.0, "c", "F", &res, NULL, NULL));
    ASSERT_NEAR(212.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(0.5, "c", "km/h", &res, NULL, NULL));
    ASSERT_NEAR(0.5 * 299792458.0 * 3.6, res, 1e-12);

    ASSERT_EQ_INT(UNIT_OK, unit_convert_by_symbol(1000.0, "meter", "kilometer", &res, NULL, NULL));
    ASSERT_NEAR(1.0, res, 1e-12);

    ASSERT_EQ_INT(UNIT_ERR_CATEGORY_MISMATCH,
                  unit_convert_by_symbol(10.0, "m", "kg", &res, NULL, NULL));
    ASSERT_EQ_INT(UNIT_ERR_UNKNOWN_UNIT,
                  unit_convert_by_symbol(10.0, "furlong", "m", &res, NULL, NULL));

    unit_category_t cat;
    ASSERT_TRUE(unit_find_category("energy", &cat));
    ASSERT_EQ_INT(UNIT_CAT_ENERGY, cat);
    ASSERT_TRUE(!unit_find_category("nonexistent", &cat));
}

static void test_value_formatting(void) {
    char buf[64];

    unit_format_value(0.0, buf, sizeof(buf));
    ASSERT_EQ_STR("0", buf);

    unit_format_value(212.0, buf, sizeof(buf));
    ASSERT_EQ_STR("212", buf);

    unit_format_value(1.602176634e-19, buf, sizeof(buf));
    ASSERT_EQ_STR("1.602177e-19", buf);
}

void run_unit_tests(void) {
    test_temperature_conversions();
    test_length_mass_time_angle();
    test_energy_pressure_speed_power_freq_data();
    test_aliases_disambiguation_and_errors();
    test_value_formatting();
}
