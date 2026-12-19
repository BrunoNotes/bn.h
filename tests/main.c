#define BN_IMPLEMENTATION
#include "../bn.h"
#include "../bn_math.h"
#include "test.h"

i32 bn_test_checks = 0;
i32 bn_test_failures = 0;

void bn_testFail(const char* expr, const char* file, int line) {
    bn_test_failures++;
    bn_logErrorf("%s:%d: check failed: %s", file, line, expr);
}

static void run_suite(const char* name, void (*suite)(void)) {
    i32 before = bn_test_failures;
    suite();
    if (bn_test_failures == before) {
        bn_logInfof("%s ok", name);
    } else {
        bn_logErrorf("%s failed", name);
    }
}

int main(void) {
    bn_logInfo("BN test");

    run_suite("util", test_util);
    run_suite("string", test_string);
    run_suite("allocator", test_allocator);
    run_suite("array", test_array);
    run_suite("hash", test_hash);
    run_suite("math", test_math);
    run_suite("file", test_file);

    if (bn_test_failures == 0) {
        bn_logInfof("all tests passed (%d checks)", bn_test_checks);
        return 0;
    }

    bn_logErrorf("%d/%d checks failed", bn_test_failures, bn_test_checks);
    return 1;
}
