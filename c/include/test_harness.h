#ifndef CORE_DS_TEST_HARNESS_H
#define CORE_DS_TEST_HARNESS_H

#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <math.h>

static int g_tests_run = 0;
static int g_tests_failed = 0;
static int g_current_failed = 0;

#define ASSERT_TRUE(expr) do { \
    if (!(expr)) { \
        fprintf(stderr, "    FAIL %s:%d: expected true: %s\n", __FILE__, __LINE__, #expr); \
        g_current_failed = 1; \
        return; \
    } \
} while (0)

#define ASSERT_FALSE(expr) ASSERT_TRUE(!(expr))

#define ASSERT_EQ_INT(expected, actual) do { \
    int64_t _e = (int64_t)(expected); \
    int64_t _a = (int64_t)(actual); \
    if (_e != _a) { \
        fprintf(stderr, "    FAIL %s:%d: expected %" PRId64 ", got %" PRId64 "\n", \
                __FILE__, __LINE__, _e, _a); \
        g_current_failed = 1; \
        return; \
    } \
} while (0)

#define ASSERT_EQ_SIZE(expected, actual) do { \
    size_t _e = (size_t)(expected); \
    size_t _a = (size_t)(actual); \
    if (_e != _a) { \
        fprintf(stderr, "    FAIL %s:%d: expected %zu, got %zu\n", \
                __FILE__, __LINE__, _e, _a); \
        g_current_failed = 1; \
        return; \
    } \
} while (0)

#define ASSERT_EQ_STR(expected, actual) do { \
    const char *_e = (expected); \
    const char *_a = (actual); \
    if ((_e == NULL && _a != NULL) || (_e != NULL && _a == NULL) || \
        (_e != NULL && strcmp(_e, _a) != 0)) { \
        fprintf(stderr, "    FAIL %s:%d: expected \"%s\", got \"%s\"\n", \
                __FILE__, __LINE__, _e ? _e : "(null)", _a ? _a : "(null)"); \
        g_current_failed = 1; \
        return; \
    } \
} while (0)

#define RUN_TEST(fn) do { \
    g_tests_run++; \
    g_current_failed = 0; \
    fn(); \
    if (g_current_failed) { \
        g_tests_failed++; \
        printf("  [FAIL] %s\n", #fn); \
    } else { \
        printf("  [PASS] %s\n", #fn); \
    } \
} while (0)

#define TEST_SUMMARY() do { \
    printf("Result: %d / %d passed\n", g_tests_run - g_tests_failed, g_tests_run); \
    return g_tests_failed == 0 ? 0 : 1; \
} while (0)

#endif /* CORE_DS_TEST_HARNESS_H */
