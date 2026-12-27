#include "test.h"

static void testCharHelpers(void) {
    bn_check(bn_charToLower('A') == 'a');
    bn_check(bn_charToLower('Z') == 'z');
    bn_check(bn_charToLower('b') == 'b');
    bn_check(bn_charToLower('7') == '7');
    bn_check(bn_charToUpper('b') == 'B');
    bn_check(bn_charToUpper('Z') == 'Z');
    bn_check(bn_charToUpper('!') == '!');

    bn_check(bn_charIsSpace(' '));
    bn_check(bn_charIsSpace('\t'));
    bn_check(bn_charIsSpace('\n'));
    bn_check(bn_charIsSpace('\r'));
    bn_check(bn_charIsSpace('\f'));
    bn_check(bn_charIsSpace('\v'));
    bn_check(!bn_charIsSpace('x'));
    bn_check(!bn_charIsSpace('\0'));

    bn_check(bn_charIsDigit('0'));
    bn_check(bn_charIsDigit('9'));
    bn_check(!bn_charIsDigit('a'));
    bn_check(!bn_charIsDigit('-'));
}

static void testMathMacros(void) {
    bn_check(bn_min(3, 7) == 3);
    bn_check(bn_min(-1, -5) == -5);
    bn_check(bn_max(3, 7) == 7);
    bn_check(bn_max(-1, -5) == -1);
    bn_check(bn_abs(-4) == 4);
    bn_check(bn_abs(4) == 4);
    bn_check(bn_clamp(5, 0, 10) == 5);
    bn_check(bn_clamp(-3, 0, 10) == 0);
    bn_check(bn_clamp(42, 0, 10) == 10);
}

static void testPow2Macros(void) {
    bn_check(bn_alignPow2(0, 8) == 0);
    bn_check(bn_alignPow2(1, 8) == 8);
    bn_check(bn_alignPow2(8, 8) == 8);
    bn_check(bn_alignPow2(9, 8) == 16);
    bn_check(bn_alignPow2(4097, 4096) == 8192);

    bn_check(bn_isPow2(1));
    bn_check(bn_isPow2(2));
    bn_check(bn_isPow2(1024));
    bn_check(!bn_isPow2(0));
    bn_check(!bn_isPow2(3));
    bn_check(!bn_isPow2(1000));
}

static void testByteMacros(void) {
    bn_check(kiloByte == 1024);
    bn_check(megaByte == 1024 * 1024);
    bn_check(kib(4) == 4096);
    bn_check(mib(2) == kib(2048));
    bn_check(gib(1) == mib(1024));
    bn_check(BN_ARRAY_GROW_FORMULA(0) > 0);
    bn_check(BN_ARRAY_GROW_FORMULA(8) == 24);
}

static void testDefer(void) {
    i32 begins = 0;
    i32 ends = 0;
    i32 body = 0;

    bn_defer(begins++, ends++) {
        body = 1;
    }

    bn_check(begins == 1);
    bn_check(body == 1);
    bn_check(ends == 1);

    i32 loop_count = 0;
    bn_defer((void)0, loop_count++) {
        for (i32 i = 0; i < 10; i++) {
            loop_count += 2;
        }
    }
    bn_check(loop_count == 21);
}

static i32 captured_logs = 0;

static void captureLog(BN_LogOpts opts, const char* fmt, va_list args) {
    (void)fmt;
    (void)args;
    if (opts.level == BN_LogLevel_Warning) {
        captured_logs++;
    }
}

static void testLogSettingsAreShared(void) {
    BN_LogHandler* previous_handler = bn_logHandler;
    bn_logHandler = captureLog;
    bn_logWarn("captured");
    bn_logHandler = previous_handler;
    bn_check(captured_logs == 1);

    bn_check(bn_testLogLevelInMain() == &bn_default_log_level);
}

void bn_testUtil(void) {
    testCharHelpers();
    testMathMacros();
    testPow2Macros();
    testByteMacros();
    testDefer();
    testLogSettingsAreShared();
}
