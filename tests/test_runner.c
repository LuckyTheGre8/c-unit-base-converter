#include "test_harness.h"

#include <stdio.h>

int g_tests_run = 0;
int g_tests_failed = 0;

int main(void) {
    run_base_tests();
    run_unit_tests();

    printf("Tests run: %d | Passed: %d | Failed: %d\n",
           g_tests_run, g_tests_run - g_tests_failed, g_tests_failed);

    return (g_tests_failed == 0) ? 0 : 1;
}
