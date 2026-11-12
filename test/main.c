#define BN_IMPLEMENTATION
#include "../bn.h"

int main(int argc, char* argv[]) {
    BN_Allocator allocator = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaGrowing,
    });

    BN_arrayi32 test_da_array = bn_daInit();

    bn_daAppend(&test_da_array, 1, &allocator);
    bn_daAppend(&test_da_array, 2, &allocator);
    bn_daAppend(&test_da_array, 3, &allocator);

    for (i32 i = 0; i < test_da_array.length; i++) {
        bn_logInfof("%d", test_da_array.items[i]);
    }

    bn_daFree(&test_da_array, &allocator);

    BN_HashTable test_hash_table = bn_htInit();

    bn_htAppend(&test_hash_table, "test1", 123, &allocator);
    bn_htAppend(&test_hash_table, "test2", 456, &allocator);
    bn_htAppend(&test_hash_table, "test3", 789, &allocator);

    bn_logInfof("%d", bn_htGet(&test_hash_table, "test2"));

    bn_hashTableFree(&test_hash_table, &allocator);

    bn_defer(bn_logInfo("Test defer begin"), bn_logInfo("Test defer end")) {
        bn_logInfo("Test defer middle");
    }

    bn_destroyAllocator(&allocator);

    return 0;
}
