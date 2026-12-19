#pragma once

#include "../bn.h"
#include "../bn_math.h"

extern i32 bn_test_checks;
extern i32 bn_test_failures;

void bn_testFail(const char* expr, const char* file, int line);

#define bn_check(cond)                                                         \
    do {                                                                       \
        bn_test_checks++;                                                      \
        if (!(cond)) {                                                         \
            bn_testFail(#cond, __FILE__, __LINE__);                           \
        }                                                                      \
    } while (0)

static inline b8 bn_nearf(f32 a, f32 b) {
    f32 d = a - b;
    return d > -1e-4f && d < 1e-4f;
}

static inline b8 bn_neard(f64 a, f64 b) {
    f64 d = a - b;
    return d > -1e-9 && d < 1e-9;
}

void test_util(void);
void test_string(void);
void test_allocator(void);
void test_array(void);
void test_hash(void);
void test_math(void);
void test_file(void);
