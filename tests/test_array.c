#include "test.h"

static void testArrayHeap(void) {
    BN_Allocator alloc = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_HeapAllocator,
    });

    bn_array(i32) items = NULL;
    bn_arrayInit(items, &alloc);
    bn_check(items != NULL);
    bn_check(bn_arrayLength(items) == 0);
    bn_check(bn_arrayCapacity(items) == BN_ARRAY_GROW_FORMULA(0));
    bn_check(bn_arrayAllocator(items) == &alloc);

    bn_arrayAppend(items, 1);
    bn_arrayAppend(items, 2);
    bn_check(bn_arrayLength(items) == 2);
    items[1] = 9;

    i32 more[] = {3, 4, 5};
    bn_arrayAppendMany(items, more, 3);
    bn_check(bn_arrayLength(items) == 5);

    i32 expected[] = {1, 9, 3, 4, 5};
    b8 ok = true;
    for (usize i = 0; i < bn_arrayLength(items); i++) {
        if (items[i] != expected[i]) {
            ok = false;
        }
    }
    bn_check(ok);

    usize count = 5000;
    for (i32 i = 0; i < (i32)count; i++) {
        bn_arrayAppend(items, i * 3);
    }
    bn_check(bn_arrayLength(items) == 5 + count);
    bn_check(bn_arrayCapacity(items) >= 5 + count);
    ok = true;
    for (usize i = 5; i < 5 + count; i++) {
        if (items[i] != (i32)((i - 5) * 3)) {
            ok = false;
        }
    }
    bn_check(ok);
    bn_check(items[0] == 1 && items[1] == 9);

    bn_arrayPop(items);
    bn_check(bn_arrayLength(items) == 4 + count);
    bn_check(items[4 + count - 1] == (i32)((count - 2) * 3));

    usize capacity_before = bn_arrayCapacity(items);
    bn_arrayReserve(items, capacity_before + 1024);
    bn_check(bn_arrayCapacity(items) >= capacity_before + 1024);
    bn_check(bn_arrayLength(items) == 4 + count);
    bn_check(items[0] == 1 && items[1] == 9 && items[2] == 3);

    bn_arrayResize(items, 2);
    bn_check(bn_arrayLength(items) == 2);
    bn_arrayResize(items, 6);
    bn_check(bn_arrayLength(items) == 6);
    bn_check(items[0] == 1 && items[1] == 9);

    bn_arrayClear(items);
    bn_check(bn_arrayLength(items) == 0);
    bn_check(bn_arrayCapacity(items) > 0);

    bn_arrayFree(items);
    bn_check(items == NULL);

    bn_arrayFree(items);

    bn_destroyAllocator(&alloc);
}

static void testArrayArena(void) {
    BN_Allocator alloc = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaGrowing,
        .reserve_size = kib(16),
        .commit_size = kib(4),
    });

    bn_array(u64) nums = NULL;
    bn_arrayInit(nums, &alloc);

    usize count = 2000;
    for (u64 i = 0; i < count; i++) {
        bn_arrayAppend(nums, i * 3);
    }
    bn_check(bn_arrayLength(nums) == count);

    b8 ok = true;
    for (usize i = 0; i < count; i++) {
        if (nums[i] != (u64)i * 3) {
            ok = false;
        }
    }
    bn_check(ok);

    // interleave other pushes so in-place extension is not possible
    for (u64 i = 0; i < count; i++) {
        u8* filler = (u8*)bn_allocatorPush(
            (BN_AllocatorParams){.size = 64, .non_zero = true}, &alloc
        );
        bn_check(filler != NULL);
        bn_arrayAppend(nums, i);
    }
    bn_check(bn_arrayLength(nums) == 2 * count);
    ok = true;
    for (u64 i = 0; i < count; i++) {
        if (nums[count + i] != i) {
            ok = false;
        }
    }
    bn_check(ok);

    for (u64 i = 0; i < 2 * count; i++) {
        bn_arrayPop(nums);
    }
    bn_check(bn_arrayLength(nums) == 0);

    bn_arrayInitReserve(nums, &alloc, 500);
    bn_check(bn_arrayCapacity(nums) == 500);
    bn_arrayAppend(nums, 42);
    bn_check(bn_arrayLength(nums) == 1);
    bn_check(nums[0] == 42);

    bn_arrayFree(nums);
    bn_check(nums == NULL);

    bn_destroyAllocator(&alloc);
}

static void testArrayTypes(void) {
    BN_Allocator alloc = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaGrowing,
        .reserve_size = mib(4),
    });

    bn_array(String) strs = NULL;
    bn_arrayInit(strs, &alloc);
    for (i32 i = 0; i < 100; i++) {
        char key[32];
        snprintf(key, sizeof(key), "item_%d", i);
        String* stored = bn_strAlloc(key, strlen(key), &alloc);
        bn_arrayAppend(strs, *stored);
    }
    bn_check(bn_arrayLength(strs) == 100);
    bn_check(strs[99].length == 7);
    bn_check(bn_strCmp(strs[99], strLit("item_99")));
    bn_check(bn_strCmp(strs[0], strLit("item_0")));
    bn_arrayFree(strs);

    typedef struct {
        u32 id;
        f64 value;
    } TestItem;

    bn_array(TestItem) items = NULL;
    bn_arrayInit(items, &alloc);
    for (u32 i = 0; i < 200; i++) {
        TestItem it = {i, (f64)i / 2.0};
        bn_arrayAppend(items, it);
    }
    bn_check(bn_arrayLength(items) == 200);
    b8 ok = true;
    for (u32 i = 0; i < 200; i++) {
        if (items[i].id != i || !bn_neard(items[i].value, (f64)i / 2.0)) {
            ok = false;
        }
    }
    bn_check(ok);
    bn_arrayFree(items);

    bn_destroyAllocator(&alloc);
}

static void testArrayStaticOverflow(void) {
    BN_Allocator alloc = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaStatic,
        .reserve_size = kib(4),
        .commit_size = kib(4),
    });
    BN_Arena* arena = (BN_Arena*)alloc.data;

    bn_array(i32) items = NULL;
    bn_arrayInit(items, &alloc);
    usize capacity = bn_arrayCapacity(items);

    usize filler_size = arena->reserve_size - bn_arenaPos(arena);
    u8* filler = bn_allocPushArray(&alloc, u8, filler_size);
    bn_check(filler != NULL);

    for (usize i = 0; i < capacity + 1; i++) {
        bn_arrayAppend(items, (i32)i + 1);
    }
    bn_check(bn_arrayLength(items) == capacity);

    i32 more[] = {7, 8, 9};
    bn_arrayAppendMany(items, more, 3);
    bn_check(bn_arrayLength(items) == capacity);

    bn_arrayResize(items, capacity + 1);
    bn_check(bn_arrayLength(items) == capacity);
    bn_check(bn_arrayCapacity(items) == capacity);
    bn_check(items[capacity - 1] == (i32)capacity);

    b8 untouched = true;
    for (usize i = 0; i < filler_size; i++) {
        if (filler[i] != 0) {
            untouched = false;
        }
    }
    bn_check(untouched);

    bn_destroyAllocator(&alloc);
}

void bn_testArray(void) {
    testArrayHeap();
    testArrayArena();
    testArrayTypes();
    testArrayStaticOverflow();
}
