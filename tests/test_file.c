#include "test.h"

static void testMkdir(void) {
    String dir = strLit("bn_test_dir");
    bn_check(bn_mkdir(dir, false) == true);
    bn_check(bn_mkdir(dir, false) == true);

    String nested = strLit("bn_test_dir/bn_mkdir_a/bn_mkdir_b");
    bn_check(bn_mkdir(nested, false) == false);
    bn_check(bn_mkdir(nested, true) == true);
    bn_check(bn_mkdir(nested, true) == true);
    bn_check(bn_remove(strLit("bn_test_dir/bn_mkdir_a"), true) == true);

    bn_remove(dir, false);
}

static void testFileIo(void) {
    String dir = strLit("bn_test_dir");
    bn_check(bn_mkdir(dir, false) == true);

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

static void testRemove(void) {
    String dir = strLit("bn_test_dir");
    bn_check(bn_mkdir(dir, false) == true);

    String path = strLit("bn_test_dir/bn_remove.txt");
    FILE* f = bn_fileOpen(path, BN_FileMode_Write);
    bn_check(f != NULL);
    if (f != NULL) {
        bn_fileClose(f);
    }

    bn_check(bn_remove(path, false) == true);
    bn_check(bn_remove(path, false) == false);
    bn_check(bn_remove(dir, false) == true);
}

static void testRemoveAll(void) {
    String dir = strLit("bn_test_dir");
    String root = strLit("bn_test_dir/bn_remove_all");
    String deep = strLit("bn_test_dir/bn_remove_all/deep");
    String file = strLit("bn_test_dir/bn_remove_all/deep/file.txt");

    bn_check(bn_mkdir(dir, false) == true);
    bn_check(bn_mkdir(root, false) == true);
    bn_check(bn_mkdir(deep, false) == true);

    FILE* f = bn_fileOpen(file, BN_FileMode_Write);
    bn_check(f != NULL);
    if (f != NULL) {
        fputs("gone", f);
        bn_fileClose(f);
    }

    bn_check(bn_remove(root, false) == false);
    bn_check(bn_remove(root, true) == true);
    bn_check(
        bn_copyDir(strLit("bn_test_dir/bn_copy_of_gone"), root, true) == false
    );
    bn_check(bn_remove(root, true) == true);
    bn_check(bn_remove(dir, true) == true);
}

static void testCopyFile(void) {
    String dir = strLit("bn_test_dir");
    String src = strLit("bn_test_dir/bn_copy_src.txt");
    String dst = strLit("bn_test_dir/bn_copy_dst.txt");

    bn_check(bn_mkdir(dir, false) == true);

    FILE* f = bn_fileOpen(src, BN_FileMode_Write);
    bn_check(f != NULL);
    if (f != NULL) {
        fputs("copy me", f);
        bn_fileClose(f);
    }

    bn_check(bn_copyFile(dst, src) == true);

    f = bn_fileOpen(dst, BN_FileMode_Read);
    bn_check(f != NULL);
    if (f != NULL) {
        char buf[16] = {0};
        usize n = fread(buf, 1, sizeof(buf) - 1, f);
        bn_check(n == 7);
        bn_check(memcmp(buf, "copy me", 7) == 0);
        bn_fileClose(f);
    }

    bn_check(bn_copyFile(strLit("bn_test_dir/bn_copy_bad.txt"), src) == true);
    bn_check(bn_copyFile(dst, dir) == false);
    bn_check(
        bn_copyFile(dst, strLit("bn_test_dir/bn_copy_missing.txt")) == false
    );
}

static void testCopyFileDiskFull(void) {
#if defined(BN_PLATFORM_LINUX)
    String src = strLit("bn_test_dir/bn_copy_src.txt");
    bn_check(bn_copyFile(strLit("/dev/full"), src) == false);
#endif
}

static void testSymlink(void) {
#if !defined(BN_PLATFORM_WINDOWS)
    String dir = strLit("bn_test_dir");
    String target = strLit("bn_test_dir/bn_symlink_target.txt");
    String link = strLit("bn_test_dir/bn_symlink.txt");

    bn_check(bn_mkdir(dir, false) == true);

    FILE* f = bn_fileOpen(target, BN_FileMode_Write);
    bn_check(f != NULL);
    if (f != NULL) {
        fputs("linked", f);
        bn_fileClose(f);
    }

    // symlink targets resolve relative to the link's own directory
    bn_check(bn_symlink(strLit("bn_symlink_target.txt"), link) == true);

    f = bn_fileOpen(link, BN_FileMode_Read);
    bn_check(f != NULL);
    if (f != NULL) {
        char buf[16] = {0};
        usize n = fread(buf, 1, sizeof(buf) - 1, f);
        bn_check(n == 6);
        bn_check(memcmp(buf, "linked", 6) == 0);
        bn_fileClose(f);
    }

    bn_check(bn_symlink(strLit("bn_symlink_target.txt"), link) == false);

    String dangling_link = strLit("bn_test_dir/bn_symlink_dangling.txt");
    bn_check(
        bn_symlink(strLit("bn_symlink_missing.txt"), dangling_link) == true
    );
#endif
}

static void testCopyDir(void) {
    String dir = strLit("bn_test_dir");
    String src = strLit("bn_test_dir/bn_copy_all_src");
    String srcDeep = strLit("bn_test_dir/bn_copy_all_src/deep");
    String srcFile = strLit("bn_test_dir/bn_copy_all_src/deep/file.txt");
    String srcTop = strLit("bn_test_dir/bn_copy_all_src/top.txt");
    String dst = strLit("bn_test_dir/bn_copy_all_dst");
    String dstFile = strLit("bn_test_dir/bn_copy_all_dst/deep/file.txt");
    String flat = strLit("bn_test_dir/bn_copy_all_flat");

    bn_check(bn_mkdir(dir, false) == true);
    bn_check(bn_mkdir(src, false) == true);
    bn_check(bn_mkdir(srcDeep, false) == true);

    FILE* f = bn_fileOpen(srcFile, BN_FileMode_Write);
    bn_check(f != NULL);
    if (f != NULL) {
        fputs("nested", f);
        bn_fileClose(f);
    }

    f = bn_fileOpen(srcTop, BN_FileMode_Write);
    bn_check(f != NULL);
    if (f != NULL) {
        fputs("top", f);
        bn_fileClose(f);
    }

    bn_check(bn_copyDir(dst, src, true) == true);

    f = bn_fileOpen(dstFile, BN_FileMode_Read);
    bn_check(f != NULL);
    if (f != NULL) {
        char buf[16] = {0};
        usize n = fread(buf, 1, sizeof(buf) - 1, f);
        bn_check(n == 6);
        bn_check(memcmp(buf, "nested", 6) == 0);
        bn_fileClose(f);
    }

    String nested_dst = strLit("bn_test_dir/bn_copy_all_nope/inner");
    bn_check(bn_copyDir(nested_dst, dst, true) == true);
    bn_check(
        bn_copyFile(
            strLit("bn_test_dir/bn_copy_check.txt"),
            strLit("bn_test_dir/bn_copy_all_nope/inner/deep/file.txt")
        ) == true
    );

    bn_check(bn_copyDir(flat, src, false) == true);
    bn_check(
        bn_copyFile(
            strLit("bn_test_dir/bn_copy_check.txt"),
            strLit("bn_test_dir/bn_copy_all_flat/top.txt")
        ) == true
    );
    bn_check(
        bn_copyFile(
            strLit("bn_test_dir/bn_copy_check.txt"),
            strLit("bn_test_dir/bn_copy_all_flat/deep/file.txt")
        ) == false
    );
}

void bn_testFile(void) {
    testMkdir();
    testFileIo();
    testRemove();
    testCopyFile();
    testCopyFileDiskFull();
    testSymlink();
    testCopyDir();
    testRemoveAll();
}
