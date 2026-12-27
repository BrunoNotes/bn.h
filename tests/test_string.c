#include "test.h"

static void testStrLit(void) {
    String name = strLit("bn.h");
    bn_check(name.length == 4);
    bn_check(name.ptr != NULL);
    bn_check(memcmp(name.ptr, "bn.h", 4) == 0);

    String empty = strLit("");
    bn_check(empty.length == 0);

    char buf[16] = "format";
    String fmt = {buf, strlen(buf)};
    char out[16] = {0};
    i32 n = snprintf(out, sizeof(out), "%.*s!", (i32)fmt.length, fmt.ptr);
    bn_check(n == 7);
    bn_check(bn_strCmp((String){out, (isize)strlen(out)}, strLit("format!")));
}

static void testStrCmp(void) {
    bn_check(bn_strCmp(strLit("abc"), strLit("abc")));
    bn_check(!bn_strCmp(strLit("abc"), strLit("abd")));
    bn_check(!bn_strCmp(strLit("abc"), strLit("ab")));
    bn_check(!bn_strCmp(strLit("abc"), strLit("abcd")));
    bn_check(bn_strCmp(strLit(""), strLit("")));

    char buf[] = "abcde";
    String sliced = {buf, 3};
    bn_check(bn_strCmp(sliced, strLit("abc")));
}

static void testStrCase(void) {
    char buf[] = "Hello World 42";
    String s = {buf, sizeof(buf) - 1};

    bn_strToLower(&s);
    bn_check(s.length == 14);
    bn_check(bn_strCmp(s, strLit("hello world 42")));

    bn_strToUpper(&s);
    bn_check(bn_strCmp(s, strLit("HELLO WORLD 42")));

    char dst[8] = {0};
    String out = bn_strToLowerBuf(strLit("LowerMe"), dst, sizeof(dst));
    bn_check(out.length == 7);
    bn_check(out.ptr == dst);
    bn_check(bn_strCmp(out, strLit("lowerme")));

    out = bn_strToUpperBuf(strLit("abc"), dst, 2);
    bn_check(out.length == 1);
    bn_check(bn_strCmp(out, strLit("A")));
}

static void testStrAlloc(void) {
    BN_Allocator alloc = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_HeapAllocator,
    });

    String* s = bn_strAlloc("hello", 5, &alloc);
    bn_check(s != NULL);
    bn_check(s->length == 5);
    bn_check(memcmp(s->ptr, "hello", 5) == 0);
    bn_check(s->ptr[5] == '\0');

    String* empty = bn_strAlloc("", 0, &alloc);
    bn_check(empty != NULL);
    bn_check(empty->length == 0);
    bn_check(empty->ptr[0] == '\0');

    char source[] = "copy me";
    String src = {source, sizeof(source) - 1};
    String* clone = bn_strClone(src, &alloc);
    bn_check(clone != NULL);
    bn_check(clone->ptr != src.ptr);
    bn_check(clone->length == src.length);
    bn_check(memcmp(clone->ptr, "copy me", 7) == 0);

    source[0] = 'C';
    bn_check(clone->ptr[0] == 'c');

    String* lit = strLitAlloc("literal", &alloc);
    bn_check(lit != NULL);
    bn_check(lit->length == 7);
    bn_check(memcmp(lit->ptr, "literal", 7) == 0);

    bn_allocatorFree(&alloc, s);
    bn_allocatorFree(&alloc, empty);
    bn_allocatorFree(&alloc, clone);
    bn_allocatorFree(&alloc, lit);
    bn_destroyAllocator(&alloc);
}

static void testStringBuilder(void) {
    BN_Allocator alloc = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaGrowing,
        .reserve_size = mib(1),
        .commit_size = kib(4),
    });

    BN_stringBuilder empty_builder = NULL;
    String empty = bn_stringBuilderToString(&empty_builder);
    bn_check(empty.ptr == NULL);
    bn_check(empty.length == 0);

    BN_stringBuilder sb = NULL;
    for (i32 i = 0; i < 10; i++) {
        bn_stringBuilderAppendf(&sb, &alloc, "%d ", i);
    }

    String line = bn_stringBuilderToString(&sb);
    bn_check(line.length == 20);
    bn_check(memcmp(line.ptr, "0 1 2 3 4 5 6 7 8 9 ", 20) == 0);

    bn_stringBuilderAppendf(&sb, &alloc, "%s=%d", "key", 42);
    line = bn_stringBuilderToString(&sb);
    bn_check(line.length == 26);
    bn_check(memcmp(line.ptr + 20, "key=42", 6) == 0);
    bn_check(line.ptr[line.length] == '\0');

    bn_arrayFree(sb);
    bn_check(sb == NULL);

    bn_destroyAllocator(&alloc);
}

static void testStringBuilderStaticOverflow(void) {
    BN_Allocator alloc = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaStatic,
        .reserve_size = kib(4),
        .commit_size = kib(4),
    });
    BN_Arena* arena = (BN_Arena*)alloc.data;

    BN_stringBuilder sb = NULL;
    bn_stringBuilderAppendf(&sb, &alloc, "hello");

    usize filler_size = arena->reserve_size -
                        bn_alignPow2(bn_arenaPos(arena), BN_ALLOCATOR_ALIGN);
    bn_check(bn_allocPushArray(&alloc, u8, filler_size) != NULL);

    bn_stringBuilderAppendf(&sb, &alloc, "%s", " this does not fit");
    String line = bn_stringBuilderToString(&sb);
    bn_check(bn_strCmp(line, strLit("hello")));
    bn_check(line.ptr[line.length] == '\0');

    bn_destroyAllocator(&alloc);
}

static void testStrSplit(void) {
    BN_Allocator alloc = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaGrowing,
        .reserve_size = mib(1),
        .commit_size = kib(4),
    });

    bn_array(String) parts = bn_strSplit(strLit("a,b,c"), ',', &alloc);
    bn_check(bn_arrayLength(parts) == 3);
    bn_check(parts[0].length == 1 && parts[0].ptr[0] == 'a');
    bn_check(parts[1].length == 1 && parts[1].ptr[0] == 'b');
    bn_check(parts[2].length == 1 && parts[2].ptr[0] == 'c');

    parts = bn_strSplit(strLit("a,,b"), ',', &alloc);
    bn_check(bn_arrayLength(parts) == 3);
    bn_check(parts[1].length == 0);

    parts = bn_strSplit(strLit("solo"), ',', &alloc);
    bn_check(bn_arrayLength(parts) == 1);
    bn_check(parts[0].length == 4);
    bn_check(parts[0].ptr == strLit("solo").ptr);

    bn_arrayFree(parts);
    bn_check(parts == NULL);

    bn_destroyAllocator(&alloc);
}

void bn_testString(void) {
    testStrLit();
    testStrCmp();
    testStrCase();
    testStrAlloc();
    testStrSplit();
    testStringBuilder();
    testStringBuilderStaticOverflow();
}
