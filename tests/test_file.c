#include "test.h"

static void test_mkdir(void) {
    String dir = strLit("bn_test_dir");
    bn_check(bn_mkdirIfNotExists(dir) == true);
    bn_check(bn_mkdirIfNotExists(dir) == true);
    remove("bn_test_dir");
}

static void test_file_io(void) {
    String dir = strLit("bn_test_dir");
    bn_check(bn_mkdirIfNotExists(dir) == true);

    String path = strLit("bn_test_dir/bn_test_file.txt");

    FILE* f = bn_fileOpen(path, BN_FileMode_Write);
    bn_check(f != NULL);
    if (f != NULL) {
        fputs("hello bn", f);
        bn_fileClose(f);
    }

    f = bn_fileOpen(path, BN_FileMode_Append);
    bn_check(f != NULL);
    if (f != NULL) {
        fputs("!", f);
        bn_fileClose(f);
    }

    f = bn_fileOpen(path, BN_FileMode_Read);
    bn_check(f != NULL);
    if (f != NULL) {
        fseek(f, 0, SEEK_END);
        bn_check(ftell(f) == 9);
        rewind(f);

        char buf[32] = {0};
        usize n = fread(buf, 1, sizeof(buf), f);
        bn_check(n == 9);
        bn_check(memcmp(buf, "hello bn!", 9) == 0);
        bn_fileClose(f);
    }

    f = bn_fileOpen(path, BN_FileMode_Write);
    bn_check(f != NULL);
    if (f != NULL) {
        bn_fileClose(f);
    }

    f = bn_fileOpen(path, BN_FileMode_Read);
    bn_check(f != NULL);
    if (f != NULL) {
        fseek(f, 0, SEEK_END);
        bn_check(ftell(f) == 0);
        bn_fileClose(f);
    }

    FILE* missing =
        bn_fileOpen(strLit("bn_test_dir/nope_missing.txt"), BN_FileMode_Read);
    bn_check(missing == NULL);

    FILE* bad_mode = bn_fileOpen(path, (BN_FileMode)99);
    bn_check(bad_mode == NULL);

    remove("bn_test_dir/bn_test_file.txt");
    remove("bn_test_dir");
}

void test_file(void) {
    test_mkdir();
    test_file_io();
}
