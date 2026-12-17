#ifndef TEST_HARNESS_H
#define TEST_HARNESS_H

#include <math.h>
#include <stdio.h>
#include <string.h>

extern int g_tests_run;
extern int g_tests_failed;

#define ASSERT_TRUE(cond) do { \
    g_tests_run++; \
    if (!(cond)) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: expected true: %s\n", __FILE__, __LINE__, #cond); \
    } \
} while (0)

#define ASSERT_EQ_INT(expected, actual) do { \
    g_tests_run++; \
    long long _e = (long long)(expected); \
    long long _a = (long long)(actual); \
    if (_e != _a) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: expected %lld, got %lld (%s)\n", \
                __FILE__, __LINE__, _e, _a, #actual); \
    } \
} while (0)

#define ASSERT_EQ_U64(expected, actual) do { \
    g_tests_run++; \
    unsigned long long _e = (unsigned long long)(expected); \
    unsigned long long _a = (unsigned long long)(actual); \
    if (_e != _a) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: expected %llu, got %llu (%s)\n", \
                __FILE__, __LINE__, _e, _a, #actual); \
    } \
} while (0)

#define ASSERT_EQ_STR(expected, actual) do { \
    g_tests_run++; \
    if (strcmp((expected), (actual)) != 0) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: expected \"%s\", got \"%s\"\n", \
                __FILE__, __LINE__, (expected), (actual)); \
    } \
} while (0)

#define ASSERT_NEAR(expected, actual, rel_tol) do { \
    g_tests_run++; \
    double _e = (expected); \
    double _a = (actual); \
    double _diff = fabs(_e - _a); \
    double _scale = fmax(1.0, fmax(fabs(_e), fabs(_a))); \
    if (!isfinite(_a) || _diff > (rel_tol) * _scale) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: expected %.12g, got %.12g (diff=%.3e)\n", \
                __FILE__, __LINE__, _e, _a, _diff); \
    } \
} while (0)

void run_base_tests(void);
void run_unit_tests(void);

#endif /* TEST_HARNESS_H */
