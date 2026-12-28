#include "test.h"

static BN_Allocator makeAlloc(void) {
    return bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaGrowing,
        .reserve_size = mib(1),
        .commit_size = kib(64),
    });
}

static String* echoCmds(BN_Allocator* alloc, String script) {
    String* cmds = bn_allocPushArray(alloc, String, 3);
#if defined(BN_PLATFORM_WINDOWS)
    cmds[0] = strLit("cmd");
    cmds[1] = strLit("/c");
#else
    cmds[0] = strLit("sh");
    cmds[1] = strLit("-c");
#endif
    cmds[2] = script;
    return cmds;
}

static void testProcessStartWait(BN_Allocator* alloc) {
    String* cmds = echoCmds(alloc, strLit("echo hello bn"));

    BN_ProcessDesc desc = {0};
    desc.command = cmds;
    desc.command_length = 3;
    desc.std_out = bn_fileOpen(
        strLit("bn_test_dir/bn_proc_out.txt"), BN_FileMode_Write
    );
    bn_check(desc.std_out != NULL);

    BN_Process process = {0};
    b8 started = bn_processStart(&desc, &process, alloc);
    bn_check(started == true);
    bn_check(process.running == true);

    if (started) {
        BN_ProcessState state = bn_processWait(&process);
        bn_check(state.signaled == false);
        bn_check(state.exit_code == 0);
        bn_check(state.success == true);
        bn_check(process.running == false);
    }

    if (desc.std_out != NULL) {
        fclose(desc.std_out);
    }

    FILE* f =
        bn_fileOpen(strLit("bn_test_dir/bn_proc_out.txt"), BN_FileMode_Read);
    bn_check(f != NULL);
    if (f != NULL) {
        char buf[32] = {0};
        usize n = fread(buf, 1, sizeof(buf) - 1, f);
        bn_check(n >= 9);
        bn_check(memcmp(buf, "hello bn", 8) == 0);
        bn_fileClose(f);
    }
}

static void testProcessExitCode(BN_Allocator* alloc) {
    String* cmds = echoCmds(alloc, strLit("exit 3"));

    BN_ProcessDesc desc = {0};
    desc.command = cmds;
    desc.command_length = 3;
    desc.std_out = bn_fileOpen(
        strLit("bn_test_dir/bn_proc_null.txt"), BN_FileMode_Write
    );
    desc.std_err = desc.std_out;

    BN_Process process = {0};
    if (bn_processStart(&desc, &process, alloc)) {
        BN_ProcessState state = bn_processWait(&process);
        bn_check(state.exit_code == 3);
        bn_check(state.success == false);
    } else {
        bn_check(false);
    }

    if (desc.std_out != NULL) {
        fclose(desc.std_out);
    }
}

static void testProcessMissing(BN_Allocator* alloc) {
    String cmds[] = {strLit("bn_definitely_missing_program_xyz")};

    BN_ProcessDesc desc = {0};
    desc.command = cmds;
    desc.command_length = bn_staticArrayLength(cmds);
    desc.std_out = bn_fileOpen(
        strLit("bn_test_dir/bn_proc_null.txt"), BN_FileMode_Write
    );
    desc.std_err = desc.std_out;

    BN_Process process = {0};
    b8 started = bn_processStart(&desc, &process, alloc);
#if defined(BN_PLATFORM_WINDOWS)
    bn_check(started == false);
#else
    if (started) {
        BN_ProcessState state = bn_processWait(&process);
        bn_check(state.success == false);
    }
#endif

    if (desc.std_out != NULL) {
        fclose(desc.std_out);
    }
}

static void testProcessWorkingDir(BN_Allocator* alloc) {
#if defined(BN_PLATFORM_WINDOWS)
    String* cmds = echoCmds(alloc, strLit("cd"));
#else
    String* cmds = echoCmds(alloc, strLit("pwd"));
#endif

    BN_ProcessDesc desc = {0};
    desc.command = cmds;
    desc.command_length = 3;
    desc.working_dir = strLit("bn_test_dir");
    desc.std_out = bn_fileOpen(
        strLit("bn_test_dir/bn_proc_dir.txt"), BN_FileMode_Write
    );

    BN_Process process = {0};
    b8 started = bn_processStart(&desc, &process, alloc);
    bn_check(started == true);

    if (started) {
        BN_ProcessState state = bn_processWait(&process);
        bn_check(state.success == true);
    }

    if (desc.std_out != NULL) {
        fclose(desc.std_out);
    }

    FILE* f =
        bn_fileOpen(strLit("bn_test_dir/bn_proc_dir.txt"), BN_FileMode_Read);
    bn_check(f != NULL);
    if (f != NULL) {
        char buf[256] = {0};
        usize n = fread(buf, 1, sizeof(buf) - 1, f);
        bn_check(n >= 11);
        bn_check(strstr(buf, "bn_test_dir") != NULL);
        bn_fileClose(f);
    }
}

static void testRunCmd(BN_Allocator* alloc) {
#if defined(BN_PLATFORM_WINDOWS)
    bn_runCmd(strLit("cmd /c \"echo hello bn\""), alloc);
#else
    bn_runCmd(strLit("sh -c \"echo hello bn\""), alloc);
#endif
    bn_runCmd(strLit("bn_definitely_missing_program_xyz"), alloc);
}

void bn_testProcess(void) {
    bn_check(bn_mkdir(strLit("bn_test_dir"), false) == true);

    BN_Allocator alloc = makeAlloc();
    testProcessStartWait(&alloc);
    testProcessExitCode(&alloc);
    testProcessMissing(&alloc);
    testProcessWorkingDir(&alloc);
    testRunCmd(&alloc);
    bn_destroyAllocator(&alloc);

    bn_check(bn_remove(strLit("bn_test_dir"), true) == true);
}
