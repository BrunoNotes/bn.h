#include "test.h"

static void test_hash_vectors(void) {
    bn_check(bn_adler32("", 0) == 0x00000001u);
    bn_check(bn_crc32("", 0) == 0x00000000u);
    bn_check(bn_crc64("", 0) == 0x0000000000000000ull);
    bn_check(bn_fnv32("", 0) == 0x811c9dc5u);
    bn_check(bn_fnv64("", 0) == 0xcbf29ce484222325ull);
    bn_check(bn_fnv32a("", 0) == 0x811c9dc5u);
    bn_check(bn_fnv64a("", 0) == 0xcbf29ce484222325ull);
    bn_check(bn_murmur32("", 0) == 0xebb6c228u);
    bn_check(bn_murmur64("", 0) == 0x8397626cd6895052ull);

    bn_check(bn_adler32("a", 1) == 0x00620062u);
    bn_check(bn_crc32("a", 1) == 0xe8b7be43u);
    bn_check(bn_crc64("a", 1) == 0x3173f427acc0a965ull);
    bn_check(bn_fnv32("a", 1) == 0x050c5d7eu);
    bn_check(bn_fnv64("a", 1) == 0xaf63bd4c8601b7beull);
    bn_check(bn_fnv32a("a", 1) == 0xe40c292cu);
    bn_check(bn_fnv64a("a", 1) == 0xaf63dc4c8601ec8cull);
    bn_check(bn_murmur32("a", 1) == 0x7fa09ea6u);
    bn_check(bn_murmur64("a", 1) == 0xe96b6245652273aeull);

    const char* hello = "hello, world!";
    usize hello_len = 13;
    bn_check(bn_adler32(hello, hello_len) == 0x21fe04aau);
    bn_check(bn_crc32(hello, hello_len) == 0x58988d13u);
    bn_check(bn_crc64(hello, hello_len) == 0xe98a99a8c2df1077ull);
    bn_check(bn_fnv32(hello, hello_len) == 0xd6e77c06u);
    bn_check(bn_fnv64(hello, hello_len) == 0xc22b88b6f5d99986ull);
    bn_check(bn_fnv32a(hello, hello_len) == 0x8a0c8a74u);
    bn_check(bn_fnv64a(hello, hello_len) == 0xe60e63e648826894ull);
    bn_check(bn_murmur32(hello, hello_len) == 0x3287afc8u);
    bn_check(bn_murmur64(hello, hello_len) == 0xce8378ef1bd9c100ull);

    const char* fox = "The quick brown fox jumps over the lazy dog";
    usize fox_len = 43;
    bn_check(bn_adler32(fox, fox_len) == 0x5bdc0fdau);
    bn_check(bn_crc32(fox, fox_len) == 0x414fa339u);
    bn_check(bn_crc64(fox, fox_len) == 0xd36ea73ce69f091cull);
    bn_check(bn_fnv32(fox, fox_len) == 0xe9c86c6eu);
    bn_check(bn_fnv64(fox, fox_len) == 0xa8b2f3117de37aceull);
    bn_check(bn_fnv32a(fox, fox_len) == 0x048fff90u);
    bn_check(bn_fnv64a(fox, fox_len) == 0xf3f9b7f5e7e47110ull);
    bn_check(bn_murmur32(fox, fox_len) == 0x2fa826cdu);
    bn_check(bn_murmur64(fox, fox_len) == 0x029a7747a564bd84ull);

    static u8 big[6000];
    for (usize i = 0; i < sizeof(big); i++) {
        big[i] = (u8)(i * 7 + 3);
    }
    bn_check(bn_adler32(big, sizeof(big)) == 0x26a8ac6eu);
    bn_check(bn_crc32(big, sizeof(big)) == 0x7fe05c7bu);
    bn_check(bn_crc64(big, sizeof(big)) == 0xbd5859922b9ef4b9ull);
    bn_check(bn_fnv32(big, sizeof(big)) == 0x1058d8d5u);
    bn_check(bn_fnv64(big, sizeof(big)) == 0x40720aedb9730bf5ull);
    bn_check(bn_fnv32a(big, sizeof(big)) == 0x6c925085u);
    bn_check(bn_fnv64a(big, sizeof(big)) == 0xd50e39869db22ba5ull);
    bn_check(bn_murmur32(big, sizeof(big)) == 0x1db738f8u);
    bn_check(bn_murmur64(big, sizeof(big)) == 0xc8107212135bdca2ull);
}

static void test_hash_properties(void) {
    static u8 data[1024];
    u64 state = 0x12345678u;
    for (usize i = 0; i < sizeof(data); i++) {
        state = state * 6364136223846793005ull + 1442695040888963407ull;
        data[i] = (u8)(state >> 33);
    }

    bn_check(bn_fnv64a(data, sizeof(data)) == bn_fnv64a(data, sizeof(data)));
    bn_check(
        bn_murmur64(data, sizeof(data)) == bn_murmur64(data, sizeof(data))
    );

    bn_check(
        bn_murmur32(data, sizeof(data)) != bn_murmur32(data, sizeof(data) - 1)
    );
    bn_check(
        bn_crc32(data, sizeof(data)) != bn_crc32(data + 1, sizeof(data) - 1)
    );

    bn_check(
        bn_murmur32_seed(data, sizeof(data), 0x9747b28c) ==
        bn_murmur32(data, sizeof(data))
    );
    bn_check(
        bn_murmur64_seed(data, sizeof(data), 0x9747b28c) ==
        bn_murmur64(data, sizeof(data))
    );
    bn_check(
        bn_murmur32_seed(data, sizeof(data), 0) !=
        bn_murmur32_seed(data, sizeof(data), 1)
    );

    u64 crc_before = bn_crc64(data, sizeof(data));
    u32 adler_before = bn_adler32(data, sizeof(data));
    data[0] ^= 0xFF;
    bn_check(bn_crc64(data, sizeof(data)) != crc_before);
    bn_check(bn_adler32(data, sizeof(data)) != adler_before);
}

static void test_hash_table_basic(void) {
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

static void test_hash_table_reserve(void) {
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

static void test_hash_table_many(void) {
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

void test_hash(void) {
    test_hash_vectors();
    test_hash_properties();
    test_hash_table_basic();
    test_hash_table_reserve();
    test_hash_table_many();
}
