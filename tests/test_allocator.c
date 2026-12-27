#include "test.h"

static void testArenaBasic(void) {
    BN_Arena* arena = bn_initArena(kib(64), kib(4), BN_ArenaType_Static);
    bn_check(arena != NULL);
    bn_check(bn_arenaPos(arena) == BN_ARENA_BASE_POS);
    bn_check(arena->type == BN_ArenaType_Static);

    i32* a = (i32*)bn_arenaPush(&arena, sizeof(i32), 0, false);
    usize after_a = bn_arenaPos(arena);
    bn_check(after_a == BN_ARENA_BASE_POS + sizeof(i32));

    i64* b = (i64*)bn_arenaPush(&arena, sizeof(i64), 0, false);
    bn_check(a != NULL);
    bn_check(b != NULL);
    bn_check(((usize)b & (BN_ALLOCATOR_ALIGN - 1)) == 0);

    *a = 123;
    *b = 456;
    bn_check(*a == 123);
    bn_check(*b == 456);
    bn_check(
        bn_arenaPos(arena) ==
        bn_alignPow2(after_a, BN_ALLOCATOR_ALIGN) + sizeof(i64)
    );

    bn_arenaPop(arena, sizeof(i64));
    bn_check(bn_arenaPos(arena) == bn_alignPow2(after_a, BN_ALLOCATOR_ALIGN));
    bn_check(*a == 123);

    usize saved = bn_arenaPos(arena);
    void* tmp = bn_arenaPush(&arena, 1024, 0, true);
    bn_check(tmp != NULL);
    bn_arenaPopTo(arena, saved);
    bn_check(bn_arenaPos(arena) == saved);

    bn_arenaPop(arena, kib(1024));
    bn_check(bn_arenaPos(arena) == BN_ARENA_BASE_POS);

    bn_destroyArena(arena);
}

static void testArenaReuseIsZeroed(void) {
    BN_Arena* arena = bn_initArena(kib(64), kib(4), BN_ArenaType_Static);

    u8* first = (u8*)bn_arenaPush(&arena, 256, 0, true);
    bn_check(first != NULL);
    memset(first, 0xAB, 256);

    usize pos = bn_arenaPos(arena);
    bn_arenaPopTo(arena, pos - 256);
    u8* second = (u8*)bn_arenaPush(&arena, 256, 0, false);
    bn_check(second == first);

    b8 all_zero = true;
    for (usize i = 0; i < 256; i++) {
        if (second[i] != 0) {
            all_zero = false;
        }
    }
    bn_check(all_zero);

    bn_destroyArena(arena);
}

static void testArenaStaticOverflow(void) {
    BN_Arena* arena = bn_initArena(kib(16), kib(4), BN_ArenaType_Static);

    void* ok = bn_arenaPush(&arena, kib(8), 0, false);
    bn_check(ok != NULL);

    void* fail = bn_arenaPush(&arena, mib(1), 0, false);
    bn_check(fail == NULL);

    bn_destroyArena(arena);
}

static void testArenaGrowth(void) {
    BN_Arena* arena = bn_initArena(kib(16), kib(4), BN_ArenaType_Growing);
    bn_check(arena->current == arena);

    usize count = 2048;
    u32* block = (u32*)bn_arenaPush(&arena, count * sizeof(u32), 0, false);
    bn_check(block != NULL);
    for (usize i = 0; i < count; i++) {
        block[i] = (u32)(i * 31 + 7);
    }

    void* big = bn_arenaPush(&arena, mib(1), 0, false);
    bn_check(big != NULL);
    bn_check(arena->current != arena);

    bn_check((u8*)block >= (u8*)arena);
    bn_check((u8*)block < (u8*)arena + arena->reserve_size);
    b8 intact = true;
    for (usize i = 0; i < count; i++) {
        if (block[i] != (u32)(i * 31 + 7)) {
            intact = false;
        }
    }
    bn_check(intact);

    void* aligned = bn_arenaPush(&arena, 33, 64, false);
    bn_check(aligned != NULL);
    bn_check(((usize)aligned & 63) == 0);

    bn_destroyArena(arena);
}

static void testArenaChainedBlockFitsAlignment(void) {
    BN_Arena* arena = bn_initArena(kib(4), kib(4), BN_ArenaType_Growing);

    usize alignment = 256;
    usize size = arena->reserve_size - BN_ARENA_BASE_POS;
    u8* data = (u8*)bn_arenaPush(&arena, size, alignment, true);
    BN_Arena* block = arena->current;

    bn_check(data != NULL);
    bn_check(block != arena);
    bn_check((usize)data % alignment == 0);
    bn_check(data + size <= (u8*)block + block->reserve_size);

    bn_destroyArena(arena);
}

static void testArenaPopToFreesChain(void) {
    BN_Arena* arena = bn_initArena(kib(16), kib(4), BN_ArenaType_Growing);

    u8* keep = (u8*)bn_arenaPush(&arena, 100, 0, true);
    memset(keep, 0x11, 100);
    usize mark = bn_arenaPos(arena);

    for (i32 i = 0; i < 40; i++) {
        u8* chunk = (u8*)bn_arenaPush(&arena, kib(4), 0, true);
        bn_check(chunk != NULL);
    }
    bn_check(arena->current != arena);

    bn_arenaPopTo(arena, mark);
    bn_check(arena->current == arena);
    bn_check(bn_arenaPos(arena) == mark);
    b8 intact = true;
    for (usize i = 0; i < 100; i++) {
        if (keep[i] != 0x11) {
            intact = false;
        }
    }
    bn_check(intact);

    bn_destroyArena(arena);
}

static void testTempArena(void) {
    BN_Arena* arena = bn_initArena(kib(64), kib(4), BN_ArenaType_Growing);

    i32* keep = (i32*)bn_arenaPush(&arena, sizeof(i32), 0, false);
    *keep = 99;

    BN_TempArena temp = bn_beginTempArena(arena);
    u8* scratch = (u8*)bn_arenaPush(&arena, 1000, 0, false);
    bn_check(scratch != NULL);
    memset(scratch, 0x5A, 1000);
    bn_check(bn_arenaPos(arena) > temp.start_pos);

    bn_endTempArena(temp);
    bn_check(bn_arenaPos(arena) == temp.start_pos);
    bn_check(*keep == 99);

    bn_destroyArena(arena);
}

static void testAllocatorArena(void) {
    BN_Allocator frame = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaGrowing,
        .reserve_size = mib(4),
        .commit_size = kib(64),
    });
    bn_check(frame.data != NULL);
    bn_check(frame.type == BN_AllocatorType_ArenaGrowing);

    f64* accum = bn_allocPushStruct(&frame, f64);
    u32* counts = bn_allocPushArray(&frame, u32, 128);
    i32* scratch = bn_allocPushStructNZ(&frame, i32);
    bn_check(accum != NULL);
    bn_check(counts != NULL);
    bn_check(scratch != NULL);
    bn_check(*accum == 0.0);

    for (usize i = 0; i < 128; i++) {
        counts[i] = (u32)i;
    }
    for (usize i = 0; i < 128; i++) {
        if (counts[i] != (u32)i) {
            bn_check(false);
        }
    }
    *scratch = -1;
    bn_check(*scratch == -1);

    bn_allocatorFree(&frame, accum);

    bn_allocatorFreeAll(&frame);
    u32* reused = bn_allocPushArray(&frame, u32, 128);
    bn_check(reused != NULL);
    b8 zeroed = true;
    for (usize i = 0; i < 128; i++) {
        if (reused[i] != 0) {
            zeroed = false;
        }
    }
    bn_check(zeroed);

    bn_destroyAllocator(&frame);
}

static void testAllocatorHeap(void) {
    BN_Allocator heap = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_HeapAllocator,
    });
    bn_check(heap.type == BN_AllocatorType_HeapAllocator);

    u8* blob = bn_allocPushArray(&heap, u8, 4096);
    bn_check(blob != NULL);
    for (usize i = 0; i < 4096; i++) {
        blob[i] = (u8)(i ^ 0x5A);
    }
    b8 intact = true;
    for (usize i = 0; i < 4096; i++) {
        if (blob[i] != (u8)(i ^ 0x5A)) {
            intact = false;
        }
    }
    bn_check(intact);

    u16* nums = bn_allocPushArray(&heap, u16, 1000);
    bn_check(nums != NULL);
    for (usize i = 0; i < 1000; i++) {
        nums[i] = (u16)i;
    }
    bn_check(nums[999] == 999);

    bn_allocatorFree(&heap, blob);
    bn_allocatorFree(&heap, nums);

    u8* again = bn_allocPushArray(&heap, u8, 64);
    bn_check(again != NULL);
    again[0] = 1;
    again[63] = 2;
    bn_check(again[0] == 1);
    bn_check(again[63] == 2);
    bn_allocatorFree(&heap, again);

    bn_destroyAllocator(&heap);
}

static void testAllocatorTemp(void) {
    BN_Allocator alloc = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_TempAllocator,
    });
    bn_check(alloc.data != NULL);
    bn_check(alloc.type == BN_AllocatorType_TempAllocator);

    u8* a = bn_allocPushArray(&alloc, u8, 256);
    bn_check(a != NULL);
    memset(a, 0x33, 256);

    bn_allocatorFreeAll(&alloc);

    u8* b = bn_allocPushArray(&alloc, u8, 256);
    bn_check(b != NULL);
    bn_check(b == a);
    b8 zeroed = true;
    for (usize i = 0; i < 256; i++) {
        if (b[i] != 0) {
            zeroed = false;
        }
    }
    bn_check(zeroed);

    i32* value = bn_allocPushStruct(&alloc, i32);
    bn_check(value != NULL);
    *value = 7;
    bn_check(*value == 7);

    bn_destroyAllocator(&alloc);
}

void bn_testAllocator(void) {
    testArenaBasic();
    testArenaReuseIsZeroed();
    testArenaStaticOverflow();
    testArenaGrowth();
    testArenaChainedBlockFitsAlignment();
    testArenaPopToFreesChain();
    testTempArena();
    testAllocatorArena();
    testAllocatorHeap();
    testAllocatorTemp();
}
