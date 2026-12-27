#include "test.h"

static void testHashVectors(void) {
    bn_check(bn_murmur64("", 0) == 0x8397626cd6895052ull);
    bn_check(bn_murmur64("a", 1) == 0xe96b6245652273aeull);

    const char* hello = "hello, world!";
    usize hello_len = 13;
    bn_check(bn_murmur64(hello, hello_len) == 0xce8378ef1bd9c100ull);

    const char* fox = "The quick brown fox jumps over the lazy dog";
    usize fox_len = 43;
    bn_check(bn_murmur64(fox, fox_len) == 0x029a7747a564bd84ull);

    static u8 big[6000];
    for (usize i = 0; i < sizeof(big); i++) {
        big[i] = (u8)(i * 7 + 3);
    }
    bn_check(bn_murmur64(big, sizeof(big)) == 0xc8107212135bdca2ull);
}

static void testHashProperties(void) {
    static u8 data[1024];
    u64 state = 0x12345678u;
    for (usize i = 0; i < sizeof(data); i++) {
        state = state * 6364136223846793005ull + 1442695040888963407ull;
        data[i] = (u8)(state >> 33);
    }

    u64 hash = bn_murmur64(data, sizeof(data));
    bn_check(bn_murmur64(data, sizeof(data)) == hash);
    bn_check(bn_murmur64(data, sizeof(data) - 1) != hash);
    bn_check(bn_murmur64Seed(data, sizeof(data), 0x9747b28c) == hash);
    bn_check(
        bn_murmur64Seed(data, sizeof(data), 0) !=
        bn_murmur64Seed(data, sizeof(data), 1)
    );

    data[0] ^= 0xFF;
    bn_check(bn_murmur64(data, sizeof(data)) != hash);
}

static void testHashTableBasic(void) {
    BN_Allocator alloc = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_HeapAllocator,
    });

    BN_HashTable settings = bn_htInit();
    bn_check(settings.items == NULL);
    bn_check(settings.length == 0);
    bn_check(settings.capacity == 0);
    bn_check(bn_htGet(&settings, "width") == NULL);

    i32 width = 800;
    i32 height = 600;
    bn_htAppend(&settings, "width", &width, &alloc);
    bn_hashTableAppend(&settings, strLit("height"), &height, &alloc);
    bn_check(settings.length == 2);
    bn_check(settings.capacity >= 2);

    i32* found = (i32*)bn_htGet(&settings, "width");
    bn_check(found == &width);
    bn_check(*found == 800);
    *found = 1920;
    bn_check(width == 1920);

    found = (i32*)bn_htGet(&settings, "height");
    bn_check(found == &height);

    bn_check(bn_htGet(&settings, "missing") == NULL);

    i32 new_width = 1024;
    bn_htAppend(&settings, "width", &new_width, &alloc);
    bn_check(settings.length == 2);
    bn_check(bn_htGet(&settings, "width") == &new_width);

    bn_hashTableFree(&settings, &alloc);
    bn_check(settings.items == NULL);
    bn_check(settings.length == 0);
    bn_check(settings.capacity == 0);

    bn_destroyAllocator(&alloc);
}

static void testHashTableReserve(void) {
    BN_Allocator alloc = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaGrowing,
    });

    BN_HashTable table = bn_htInit();
    bn_hashTableReserve(&table, 100, &alloc);
    bn_check(table.items != NULL);
    bn_check(table.capacity >= 100);
    bn_check(table.length == 0);

    i32 value = 1;
    bn_hashTableAppend(&table, strLit("one"), &value, &alloc);
    bn_check(table.length == 1);
    bn_check(bn_htGet(&table, "one") == &value);

    bn_hashTableFree(&table, &alloc);
    bn_destroyAllocator(&alloc);
}

static void testHashTableMany(void) {
    BN_Allocator alloc = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaGrowing,
        .reserve_size = kib(16),
        .commit_size = kib(4),
    });

    const usize count = 1000;
    BN_HashTable table = bn_htInit();
    for (usize i = 0; i < count; i++) {
        char key[32];
        snprintf(key, sizeof(key), "key_%zu", i);
        String* stored = bn_strAlloc(key, strlen(key), &alloc);
        i32* value = bn_allocPushStruct(&alloc, i32);
        *value = (i32)i;
        bn_hashTableAppend(&table, *stored, value, &alloc);
    }

    bn_check(table.length == count);
    bn_check(table.capacity >= count);

    b8 ok = true;
    for (usize i = 0; i < count; i++) {
        char key[32];
        snprintf(key, sizeof(key), "key_%zu", i);
        String lookup = {key, strlen(key)};
        void* found = bn_hashTableGet(&table, lookup);
        if (found == NULL || *(i32*)found != (i32)i) {
            ok = false;
        }
    }
    bn_check(ok);

    bn_check(bn_htGet(&table, "key_1000") == NULL);
    bn_check(bn_htGet(&table, "no_such_key") == NULL);

    bn_hashTableFree(&table, &alloc);
    bn_check(table.length == 0);

    bn_destroyAllocator(&alloc);
}

static void testHashTableStaticOverflow(void) {
    BN_Allocator alloc = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaStatic,
        .reserve_size = kib(64),
        .commit_size = kib(4),
    });
    BN_Arena* arena = (BN_Arena*)alloc.data;

    i32 value = 1;
    BN_HashTable table = bn_htInit();
    bn_htAppend(&table, "first", &value, &alloc);
    usize capacity = table.capacity;

    usize filler_size = arena->reserve_size - bn_arenaPos(arena);
    bn_check(bn_allocPushArray(&alloc, u8, filler_size) != NULL);

    static char keys[BN_HASH_TABLE_INITIAL_CAPACITY / 2][16];
    for (usize i = 0; i < bn_staticArrayLength(keys); i++) {
        i32 n = snprintf(keys[i], sizeof(keys[i]), "key_%zu", i);
        String key = {keys[i], (isize)n};
        bn_hashTableAppend(&table, key, &value, &alloc);
    }
    bn_check(table.items != NULL);
    bn_check(table.capacity == capacity);
    bn_check(table.length == capacity / 2);
    bn_check(bn_htGet(&table, "key_0") == &value);

    i32 new_value = 2;
    bn_htAppend(&table, "first", &new_value, &alloc);
    bn_check(bn_htGet(&table, "first") == &new_value);

    BN_HashTable empty = bn_htInit();
    bn_htAppend(&empty, "first", &value, &alloc);
    bn_check(empty.length == 0);
    bn_check(empty.capacity == 0);
    bn_check(bn_htGet(&empty, "first") == NULL);

    bn_destroyAllocator(&alloc);
}

void bn_testHash(void) {
    testHashVectors();
    testHashProperties();
    testHashTableBasic();
    testHashTableReserve();
    testHashTableMany();
    testHashTableStaticOverflow();
}
