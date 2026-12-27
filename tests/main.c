#define BN_IMPLEMENTATION
#include "../bn.h"
#include "../bn_math.h"
#include "test.h"

i32 bn_testChecks = 0;
i32 bn_testFailures = 0;

void bn_testFail(const char* expr, const char* file, int line) {
    bn_testFailures++;
    bn_logErrorf("%s:%d: check failed: %s", file, line, expr);
}

BN_LogLevel* bn_testLogLevelInMain(void) {
    return &bn_default_log_level;
}

static void runSuite(const char* name, void (*suite)(void)) {
    i32 before = bn_testFailures;
    suite();
    if (bn_testFailures == before) {
        bn_logInfof("%s ok", name);
    } else {
        bn_logErrorf("%s failed", name);
    }
}

int main(void) {
    bn_logInfo("BN test");

    runSuite("util", bn_testUtil);
    runSuite("string", bn_testString);
    runSuite("allocator", bn_testAllocator);
    runSuite("array", bn_testArray);
    runSuite("hash", bn_testHash);
    runSuite("math", bn_testMath);
    runSuite("file", bn_testFile);
    runSuite("process", bn_testProcess);

    if (bn_testFailures == 0) {
        bn_logInfof("all tests passed (%d checks)", bn_testChecks);
        return 0;
    }

    bn_logErrorf("%d/%d checks failed", bn_testFailures, bn_testChecks);
    return 1;
}
