#pragma once

#include "../bn.h"
#include "../bn_math.h"

extern i32 bn_testChecks;
extern i32 bn_testFailures;

void bn_testFail(const char* expr, const char* file, int line);

BN_LogLevel* bn_testLogLevelInMain(void);

#define bn_check(cond)                                                         \
    do {                                                                       \
        bn_testChecks++;                                                       \
        if (!(cond)) {                                                         \
            bn_testFail(#cond, __FILE__, __LINE__);                            \
        }                                                                      \
    } while (0)

void bn_testUtil(void);
void bn_testString(void);
void bn_testAllocator(void);
void bn_testArray(void);
void bn_testHash(void);
void bn_testMath(void);
void bn_testFile(void);
void bn_testProcess(void);
