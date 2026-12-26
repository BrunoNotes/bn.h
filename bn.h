#pragma once

/*
BrunoNotes C helper lib

References:
- nob.h (https://github.com/tsoding/nob.h)
- odin (https://odin-lang.org)
- gb.h (https://github.com/gingerBill/gb)
- MagicalBat (https://www.youtube.com/@Magicalbat)
- Raddebugger - (https://github.com/EpicGames/raddebugger)

#define BN_IMPLEMENTATION
#include "bn.h"

## Name Format (rule of thumb)

- camelCase for functions
- TitleCase for types
- snake_case for variables and files
- types are prefixed with BN_, the rest with bn_
*/

// clang-format off

#if defined(_WIN32) || defined(_WIN64)
    #if !defined(BN_PLATFORM_WINDOWS)
        #define BN_PLATFORM_WINDOWS
    #endif
#elif defined(__APPLE__) && defined(__MACH__)
    #if !defined(BN_PLATFORM_OSX)
        #define BN_PLATFORM_OSX
    #endif
#elif defined(__linux__)
    #if !defined(BN_PLATFORM_LINUX)
        #define BN_PLATFORM_LINUX
    #endif
#else
    #error "BN: Platform not suported"
#endif

#if !defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    // use malloc for other platforms as fallback
    #if defined(BN_PLATFORM_LINUX) || defined(BN_PLATFORM_WINDOWS)
        #define BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY
    #endif
#endif

#if !defined(BN_DEBUG)
    #if defined(DEBUG)
        #define BN_DEBUG true
    #else
        #define BN_DEBUG false
    #endif
#endif

// clang-format on

#if defined(__cplusplus)
extern "C" {
#endif

// clang-format off
#if defined(BN_PLATFORM_LINUX) || defined(BN_PLATFORM_OSX)
    #if !defined(_GNU_SOURCE)
        #define _GNU_SOURCE
    #endif
#endif

#if !defined(thread_local)
    #if !defined(__cplusplus)
        #define thread_local _Thread_local
    #endif
#endif

#include <stdio.h>

#if defined(__GNUC__)
    #if !defined(_VA_LIST_DEFINED)
        typedef __gnuc_va_list va_list;
        #define _VA_LIST_DEFINED
    #endif
#else
    #include <stdarg.h>
#endif

#if !defined(va_arg)
    #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
        /* C23 uses a special builtin. */
        #define va_start(...) __builtin_c23_va_start(__VA_ARGS__)
    #else
        /* Versions before C23 do require the second parameter. */
        #define va_start(ap, param) __builtin_va_start(ap, param)
    #endif

    #define va_end(ap) __builtin_va_end(ap)
    #define va_arg(ap, T) __builtin_va_arg(ap, T)
#endif

#if _MSC_VER
    #include <intrin.h>
    #if !defined(debugBreak)
        #define debugBreak() __debugbreak()
    #endif
#else
    #if !defined(debugBreak)
        #define debugBreak() __builtin_trap()
    #endif
#endif
// clang-format on

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <errno.h>

// clang-format off
#if defined(BN_PLATFORM_WINDOWS)
    #include <windows.h>
    #include <io.h>
    #include <direct.h>
#else
    #include <dirent.h>
    #include <sys/mman.h>
    #include <sys/stat.h>
    #include <sys/wait.h>
    #include <unistd.h>
#endif

#if !defined(BN_IS_TERMINAL)
    #if defined(BN_PLATFORM_WINDOWS)
        #define BN_IS_TERMINAL(stream) _isatty(_fileno(stream))
    #else
        #define BN_IS_TERMINAL(stream) isatty(fileno(stream))
    #endif
#endif

// clang-format on

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

static_assert(sizeof(i8) == 1, "");
static_assert(sizeof(i16) == 2, "");
static_assert(sizeof(i32) == 4, "");
static_assert(sizeof(i64) == 8, "");

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

static_assert(sizeof(u8) == 1, "");
static_assert(sizeof(u16) == 2, "");
static_assert(sizeof(u32) == 4, "");
static_assert(sizeof(u64) == 8, "");

static_assert(sizeof(u8) == sizeof(i8), "");
static_assert(sizeof(u16) == sizeof(i16), "");
static_assert(sizeof(u32) == sizeof(i32), "");
static_assert(sizeof(u64) == sizeof(i64), "");

typedef i8 b8;
typedef i32 b32;
typedef i64 b64;

typedef float f32;
typedef double f64;

static_assert(sizeof(f32) == 4, "");
static_assert(sizeof(f64) == 8, "");

typedef size_t usize;
typedef ptrdiff_t isize;

// clang-format off
#if !defined(u8_Min)
    #define u8_Min 0u
#endif
#if !defined(u8_Max)
    #define u8_Max 0xffu
#endif
#if !defined(i8_Min)
    #define i8_Min (-0x7f - 1)
#endif
#if !defined(i8_Max)
    #define i8_Max 0x7f
#endif

#if !defined(u16_Min)
    #define u16_Min 0u
#endif
#if !defined(u16_Max)
    #define u16_Max 0xffffu
#endif
#if !defined(i16_Min)
    #define i16_Min (-0x7fff - 1)
#endif
#if !defined(i16_Max)
    #define i16_Max 0x7fff
#endif

#if !defined(u32_Min)
    #define u32_Min 0u
#endif
#if !defined(u32_Max)
    #define u32_Max 0xffffffffu
#endif
#if !defined(i32_Min)
    #define i32_Min (-0x7fffffff - 1)
#endif
#if !defined(i32_Max)
    #define i32_Max 0x7fffffff
#endif

#if !defined(u64_Min)
    #define u64_Min 0ull
#endif
#if !defined(u64_Max)
    #define u64_Max 0xffffffffffffffffull
#endif
#if !defined(i64_Min)
    #define i64_Min (-0x7fffffffffffffffll - 1)
#endif
#if !defined(i64_Max)
    #define i64_Max 0x7fffffffffffffffll
#endif

#if !defined(f32_Min)
    #define f32_Min 1.17549435e-38f
#endif
#if !defined(f32_Max)
    #define f32_Max 3.40282347e+38f
#endif

#if !defined(f64_Min)
    #define f64_Min 2.2250738585072014e-308
#endif
#if !defined(f64_Max)
    #define f64_Max 1.7976931348623157e+308
#endif

#if !defined(NULL)
    #if defined(__cplusplus)
        #if __cplusplus >= 201103L
            #define NULL nullptr
        #else
            #define NULL 0
        #endif
    #else
        #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
            #define NULL nullptr
        #else
            #define NULL ((void*)0)
        #endif
    #endif
#endif

#if !defined(bn_staticArrayLength)
    #define bn_staticArrayLength(a) (sizeof(a) / sizeof(a[0]))
#endif

// clang-format on

char bn_charToLower(char c);
char bn_charToUpper(char c);
b8 bn_charIsSpace(char c);
b8 bn_charIsDigit(char c);

#if 0 // Example
void string_example(void) {
    String name = strLit("bn.h");

    bn_logInfof("%.*s", strFmt(name));
    assert(name.length == 4);
}
#endif

typedef struct {
    char* ptr;
    isize length;
} String;

// TODO: make a sort string
// TODO: make a trim string

// clang-format off
#if !defined(strLit)
    #define strLit(s) (String){(char*)(s), sizeof((s)) - 1} // makes a string from char*
#endif
#if !defined(strFmt)
    #define strFmt(s) (i32)(s).length, (s).ptr // to be used with "%.*s" in printf for example
#endif

#if !defined(strLitAlloc)
    #define strLitAlloc(s, alloc) ({                                           \
            String* result = bn_allocPushStruct((alloc), String);              \
            *result = strLit(s);                                               \
            result;                                                            \
        })
#endif

b8 bn_strCmp(String a, String b);
void bn_strToLower(String* str);
void bn_strToUpper(String* str);
String bn_strToLowerBuf(String src, char* buf, isize cap);
String bn_strToUpperBuf(String src, char* buf, isize cap);

#if !defined(byte)
    #define byte 1
#endif
#if !defined(kiloByte)
    #define kiloByte (usize)(1024 * byte)
#endif
#if !defined(megaByte)
    #define megaByte (usize)(1024 * kiloByte)
#endif
#if !defined(gigaByte)
    #define gigaByte (usize)(1024 * megaByte)
#endif
#if !defined(teraByte)
    #define teraByte (usize)(1024 * gigaByte)
#endif
#if !defined(petaByte)
    #define petaByte (usize)(1024 * teraByte)
#endif
#if !defined(exaByte)
    #define exaByte (usize)(1024 * petaByte)
#endif

#if !defined(kib)
    #define kib(n) ((usize)(n) * kiloByte)
#endif
#if !defined(mib)
    #define mib(n) ((usize)(n) * megaByte)
#endif
#if !defined(gib)
    #define gib(n) ((usize)(n) * gigaByte)
#endif

// for alignment
#ifndef BN_ALLOCATOR_MIN_SIZE
    #define BN_ALLOCATOR_MIN_SIZE kib(4)
#endif

#if !defined(bn_min)
    #define bn_min(a, b) (((a) < (b)) ? (a) : (b))
#endif
#if !defined(bn_max)
    #define bn_max(a, b) (((a) > (b)) ? (a) : (b))
#endif
#if !defined(bn_abs)
    #define bn_abs(x) ((x) < 0 ? -(x) : (x))
#endif
#if !defined(bn_clamp)
    #define bn_clamp(x, lower, upper) bn_min(bn_max((x), (lower)), (upper))
#endif

// clang-format off
#if !defined(bn_alignPow2)
    #define bn_alignPow2(x, b) (((x) + (b) - 1) & (~((b) - 1)))
#endif
#if !defined(bn_isPow2)
    #define bn_isPow2(x) ((x) != 0 && (((x) & ((x) - 1)) == 0))
#endif

#if 0 // Example
void defer_example(BN_Arena* arena) {
    bn_defer(bn_logDebug("enter"), bn_logDebug("leave")) {
        // code here
    }
}
#endif

#if !defined(bn_defer)
    #define bn_defer(begin, end)                                               \
        for (i8 _bn_defer_latch = (begin, 0); _bn_defer_latch < 1;             \
             _bn_defer_latch = 1, end)
#endif
// clang-format on

typedef enum {
    BN_LogLevel_Debug = 0,
    BN_LogLevel_Info = 1,
    BN_LogLevel_Warning = 2,
    BN_LogLevel_Error = 3,
    BN_LogLevel_Panic = 4,
} BN_LogLevel;

typedef struct {
    BN_LogLevel level;
    b8 terminal_colors;
} BN_LogOpts;

void bn_defaultLogHandler(BN_LogOpts opts, const char* fmt, va_list args);

typedef void(BN_LogHandler)(BN_LogOpts opts, const char* fmt, va_list args);

void bn_log(BN_LogLevel level, const char* fmt, ...);

// clang-format off
#if !defined(bn_logInfo)
    #define bn_logInfo(message) bn_log(BN_LogLevel_Info, message)
#endif
#if !defined(bn_logInfof)
    #define bn_logInfof(...) bn_log(BN_LogLevel_Info, __VA_ARGS__)
#endif
#if !defined(bn_logWarn)
    #define bn_logWarn(message) bn_log(BN_LogLevel_Warning, message)
#endif
#if !defined(bn_logWarnf)
    #define bn_logWarnf(...) bn_log(BN_LogLevel_Warning, __VA_ARGS__)
#endif
#if !defined(bn_logError)
    #define bn_logError(message) bn_log(BN_LogLevel_Error, message)
#endif
#if !defined(bn_logErrorf)
    #define bn_logErrorf(...) bn_log(BN_LogLevel_Error, __VA_ARGS__)
#endif
#if !defined(bn_logPanic)
    #define bn_logPanic(message) bn_log(BN_LogLevel_Panic, message)
#endif
#if !defined(bn_logPanicf)
    #define bn_logPanicf(...) bn_log(BN_LogLevel_Panic, __VA_ARGS__)
#endif
#if !defined(bn_logDebug)
    #define bn_logDebug(message) bn_log(BN_LogLevel_Debug, message)
#endif
#if !defined(bn_logDebugf)
    #define bn_logDebugf(...) bn_log(BN_LogLevel_Debug, __VA_ARGS__)
#endif
// clang-format on

static BN_LogLevel bn_default_log_level =
    BN_DEBUG ? BN_LogLevel_Debug : BN_LogLevel_Info;
static BN_LogHandler* bn_logHandler = NULL;

usize bn_platformGetPageSize(void);
void* bn_platformMemReserve(usize size);
b8 bn_platformMemCommit(void* ptr, usize size);
b8 bn_platformMemDecommit(void* ptr, usize size);
b8 bn_platformMemRelease(void* ptr, usize size);

typedef enum {
    BN_ArentaType_Static,
    BN_ArenaType_Growing,
} BN_ArenaType;

typedef struct BN_Arena BN_Arena;
struct BN_Arena {
    BN_Arena* current;
    BN_Arena* prev;
    usize reserve_size;
    usize commit_size;
    usize base_pos;
    usize pos;
    usize commit_pos;
    usize max_used_pos;
    BN_ArenaType type;
};

// clang-format off
#if !defined(BN_ARENA_BASE_POS)
    #define BN_ARENA_BASE_POS (sizeof(BN_Arena))
#endif
#if !defined(BN_ALLOCATOR_ALIGN)
    #define BN_ALLOCATOR_ALIGN (sizeof(void*))
#endif
// clang-format on

BN_Arena*
bn_initArena(usize reserve_size, usize commit_size, BN_ArenaType type);
void bn_destroyArena(BN_Arena* arena);

void* bn_arenaPush(BN_Arena** arena, usize size, usize alignment, b8 non_zero);
b8 bn_arenaTryExtend(
    BN_Arena** arena, void* ptr, usize old_size, usize new_size
);
usize bn_arenaPos(BN_Arena* arena);
void bn_arenaPop(BN_Arena* arena, usize size);
void bn_arenaPopTo(BN_Arena* arena, usize pos);

typedef struct {
    BN_Arena* arena;
    usize start_pos;
} BN_TempArena;

BN_TempArena bn_beginTempArena(BN_Arena* arena);
void bn_endTempArena(BN_TempArena temp);

void* bn_heapAllocatorPush(usize size, usize alignment, b8 non_zero);
void bn_heapAllocatorFree(void* data, usize size);

typedef enum {
    BN_AllocatorType_ArenaStatic,
    BN_AllocatorType_ArenaGrowing,
    BN_AllocatorType_HeapAllocator,
    BN_AllocatorType_TempAllocator,
} BN_AllocatorType;

typedef struct {
    usize reserve_size;
    usize commit_size;
    BN_AllocatorType type;
} BN_AllocatorInitParams;

typedef struct {
    usize size;
    b8 non_zero;
    usize alignment;
} BN_AllocatorParams;

typedef struct {
    BN_AllocatorType type;
    void* data;
    usize size;
    BN_TempArena _temp;
} BN_Allocator;

#if 0 // Example
void allocatorExample(void) {
    BN_Allocator frame = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaGrowing,
        .reserve_size = mib(4), // virtual only; pages commit lazily per chunk
        .commit_size = kib(64),
    });

    f64* accum = bn_allocPushStruct(&frame, f64); // zero-filled
    u32* counts = bn_allocPushArray(&frame, u32, 128); // zero-filled
    i32* scratch = bn_allocPushStructNZ(&frame, i32); // raw memory
    *accum = 0.0;

    for (usize i = 0; i < 128; i++) {
        counts[i] = (u32)i;
    }

    bn_allocatorFree(&frame, accum); // arenas: no-op, lifetime is the arena's
    bn_allocatorFreeAll(&frame);     // reset: the next push reuses the space

    BN_TempArena temp = bn_beginTempArena((BN_Arena*)frame.data);
    u8* tmp = bn_allocPushStruct(&frame, u8);
    (void)tmp;
    bn_endTempArena(temp); // frees everything pushed after begin

    (void)scratch;
    bn_destroyAllocator(&frame);

    BN_Allocator heap = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_HeapAllocator, // malloc-like: free works
    });
    u8* blob = bn_allocPushArray(&heap, u8, 4096);
    bn_allocatorFree(&heap, blob); // real release, size recovered from header
    bn_destroyAllocator(&heap);    // does NOT free leaked blocks
}
#endif

BN_Allocator bn_initAllocator(BN_AllocatorInitParams params);
void bn_destroyAllocator(BN_Allocator* alloc);

void* bn_allocatorPush(BN_AllocatorParams params, BN_Allocator* alloc);
void bn_allocatorFree(BN_Allocator* alloc, void* data);
void bn_allocatorFreeAll(BN_Allocator* alloc);

// clang-format off
#if !defined(bn_allocPushStruct)
    #define bn_allocPushStruct(alloc, T)                                       \
        (T*)bn_allocatorPush(                                                  \
            (BN_AllocatorParams){.size = sizeof(T), .non_zero = false}, (alloc)\
        )
#endif
#if !defined(bn_allocPushStructNZ)
    #define bn_allocPushStructNZ(alloc, T)                                     \
        (T*)bn_allocatorPush(                                                  \
            (BN_AllocatorParams){.size = sizeof(T), .non_zero = true}, (alloc) \
        )
#endif
#if !defined(bn_allocPushArray)
    #define bn_allocPushArray(alloc, T, len)                                   \
        (T*)bn_allocatorPush(                                                  \
            (BN_AllocatorParams){                                              \
                .size = sizeof(T) * (len), .non_zero = false                   \
            },                                                                 \
            (alloc)                                                            \
        )
#endif
#if !defined(bn_allocPushArrayNZ)
    #define bn_allocPushArrayNZ(alloc, T, len)                                 \
        (T*)bn_allocatorPush(                                                  \
            (BN_AllocatorParams){                                              \
                .size = sizeof(T) * (len), .non_zero = true                    \
            },                                                                 \
            (alloc)                                                            \
        )
#endif
// clang-format on

#if 0 // Example
void arrayExample(BN_Allocator* arena) {
    bn_array(i32) items = NULL;
    bn_arrayInit(items, arena);

    bn_arrayAppend(items, 1);
    bn_arrayAppend(items, 2);

    items[1] = 9;

    for (usize i = 0; i < bn_arrayLength(items); i++) {
        bn_logDebugf("%d", items[i]);
    }

    i32 more[] = {3, 4, 5};
    bn_arrayAppendMany(items, more, 3);

    bn_arrayPop(items);                            // drop the last element
    bn_arrayReserve(items, 1024);                  // capacity up, length kept
    bn_arrayResize(items, 2);                      // length down
    bn_arrayClear(items);                          // length to 0, keeps memory
    assert(bn_arrayCapacity(items) > 0);

    assert(items != NULL);

    bn_arrayFree(items);
}
#endif

// based on gb_array (gb.h)
typedef struct {
    BN_Allocator* allocator;
    usize length;
    usize capacity;
} BN_arrayHeader;

void* bn__arraySetCapacity(void* array, usize capacity, usize element_size);

// clang-format off
#if !defined(bn_array)
    #define bn_array(T) T*
#endif

#if !defined(BN_ARRAY_HEADER)
    #define BN_ARRAY_HEADER(x) ((BN_arrayHeader*)(x)-1)
#endif

#if !defined(BN_ARRAY_GROW_FORMULA)
    #define BN_ARRAY_GROW_FORMULA(x) (2 * (x) + 8)
#endif

#if !defined(bn_arrayLength)
    #define bn_arrayLength(x) (BN_ARRAY_HEADER(x)->length)
#endif
#if !defined(bn_arrayCapacity)
    #define bn_arrayCapacity(x) (BN_ARRAY_HEADER(x)->capacity)
#endif
#if !defined(bn_arrayAllocator)
    #define bn_arrayAllocator(x) (BN_ARRAY_HEADER(x)->allocator)
#endif

#if !defined(bn_arrayInitReserve)
    #define bn_arrayInitReserve(x, allocator_, capacity_)                      \
        do {                                                                   \
            void** bn__array_ = (void**)&(x);                                  \
            usize bn__capacity = (usize)(capacity_);                           \
            BN_arrayHeader* bn__ah = (BN_arrayHeader*)bn_allocatorPush(        \
                (BN_AllocatorParams){                                          \
                    .size =                                                    \
                        sizeof(BN_arrayHeader) + sizeof(*(x)) * bn__capacity,  \
                    .non_zero = false                                          \
                },                                                             \
                (allocator_)                                                   \
            );                                                                 \
            assert(bn__ah != NULL);                                            \
            if (bn__ah == NULL) {                                              \
                *bn__array_ = NULL;                                            \
            } else {                                                           \
                bn__ah->allocator = (allocator_);                              \
                bn__ah->length = 0;                                            \
                bn__ah->capacity = bn__capacity;                               \
                *bn__array_ = (void*)(bn__ah + 1);                             \
            }                                                                  \
        } while (0)
#endif

#if !defined(bn_arrayInit)
    #define bn_arrayInit(x, allocator)                                         \
        bn_arrayInitReserve(x, allocator, BN_ARRAY_GROW_FORMULA(0))
#endif

#if !defined(bn_arraySetCapacity)
    #define bn_arraySetCapacity(x, capacity)                                   \
        do {                                                                   \
            if ((x) != NULL) {                                                 \
                void** bn__array_ = (void**)&(x);                              \
                *bn__array_ =                                                  \
                    bn__arraySetCapacity((x), (usize)(capacity), sizeof(*(x)));\
            }                                                                  \
        } while (0)
#endif

#if !defined(bn_arrayGrow)
    #define bn_arrayGrow(x, min_capacity)                                      \
        do {                                                                   \
            usize bn__new_capacity =                                           \
                BN_ARRAY_GROW_FORMULA(bn_arrayCapacity(x));                    \
            if (bn__new_capacity < (usize)(min_capacity)) {                    \
                bn__new_capacity = (usize)(min_capacity);                      \
            }                                                                  \
            bn_arraySetCapacity(x, bn__new_capacity);                          \
        } while (0)
#endif

#if !defined(bn_arrayAppend)
    #define bn_arrayAppend(x, item)                                            \
        do {                                                                   \
            assert((x) != NULL);                                               \
            if (bn_arrayCapacity(x) < bn_arrayLength(x) + 1) {                 \
                bn_arrayGrow(x, 0);                                            \
            }                                                                  \
            assert(bn_arrayCapacity(x) > bn_arrayLength(x));                   \
            (x)[bn_arrayLength(x)++] = (item);                                 \
        } while (0)
#endif

#if !defined(bn_arrayAppendMany)
    #define bn_arrayAppendMany(x, items, item_count)                           \
        do {                                                                   \
            assert((x) != NULL);                                               \
            usize bn__item_count = (usize)(item_count);                        \
            assert(sizeof((items)[0]) == sizeof((x)[0]));                      \
            if (bn_arrayCapacity(x) < bn_arrayLength(x) + bn__item_count) {    \
                bn_arrayGrow(x, bn_arrayLength(x) + bn__item_count);           \
            }                                                                  \
            memcpy(                                                            \
                (x) + bn_arrayLength(x), (items),                              \
                sizeof((x)[0]) * bn__item_count                                \
            );                                                                 \
            bn_arrayLength(x) += bn__item_count;                               \
        } while (0)
#endif

#if !defined(bn_arrayPop)
    #define bn_arrayPop(x)                                                     \
        do {                                                                   \
            assert((x) != NULL);                                               \
            assert(bn_arrayLength(x) > 0);                                     \
            bn_arrayLength(x)--;                                               \
        } while (0)
#endif

#if !defined(bn_arrayClear)
    #define bn_arrayClear(x)                                                   \
        do {                                                                   \
            assert((x) != NULL);                                               \
            bn_arrayLength(x) = 0;                                             \
        } while (0)
#endif

#if !defined(bn_arrayResize)
    #define bn_arrayResize(x, new_length)                                      \
        do {                                                                   \
            assert((x) != NULL);                                               \
            usize bn__new_length = (usize)(new_length);                        \
            if (bn_arrayCapacity(x) < bn__new_length) {                        \
                bn_arrayGrow(x, bn__new_length);                               \
            }                                                                  \
            bn_arrayLength(x) = bn__new_length;                                \
        } while (0)
#endif

#if !defined(bn_arrayReserve)
    #define bn_arrayReserve(x, new_capacity)                                   \
        do {                                                                   \
            assert((x) != NULL);                                               \
            if (bn_arrayCapacity(x) < (usize)(new_capacity)) {                 \
                bn_arraySetCapacity(x, new_capacity);                          \
            }                                                                  \
        } while (0)
#endif

#if !defined(bn_arrayFree)
    #define bn_arrayFree(x)                                                    \
        do {                                                                   \
            if ((x) != NULL) {                                                 \
                BN_arrayHeader* bn__ah = BN_ARRAY_HEADER(x);                   \
                bn_allocatorFree(bn__ah->allocator, bn__ah);                   \
                (x) = NULL;                                                    \
            }                                                                  \
        } while (0)
#endif
// clang-format on

static_assert(BN_ARRAY_GROW_FORMULA(0) > 0, "");

#if 0 // Example
void string_builder_example(BN_Allocator* arena) {
    BN_stringBuilder sb = NULL; // lazily initialized on first appendf

    for (i32 i = 0; i < 10; i++) {
        bn_stringBuilderAppendf(&sb, arena, "%d ", i);
    }

    String line = bn_stringBuilderToString(&sb);
    bn_logInfof("%.*s", strFmt(line)); // "0 1 2 3 4 5 6 7 8 9 "

    bn_arrayFree(sb);
}
#endif

typedef bn_array(char) BN_stringBuilder;

void bn_stringBuilderAppendf(
    BN_stringBuilder* builder, BN_Allocator* allocator, const char* fmt, ...
);
String bn_stringBuilderToString(BN_stringBuilder* builder);

// Hashing and Checksum Functions (ported from gb.h)
u32 bn_adler32(void const* data, usize len);

u32 bn_crc32(void const* data, usize len);
u64 bn_crc64(void const* data, usize len);

u32 bn_fnv32(void const* data, usize len);
u64 bn_fnv64(void const* data, usize len);
u32 bn_fnv32a(void const* data, usize len);
u64 bn_fnv64a(void const* data, usize len);

// default seed 0x9747b28c
u32 bn_murmur32(void const* data, usize len);
u64 bn_murmur64(void const* data, usize len);

u32 bn_murmur32Seed(void const* data, usize len, u32 seed);
u64 bn_murmur64Seed(void const* data, usize len, u64 seed);

#if 0 // Example
void hashTableExample(BN_Allocator* arena) {
    BN_HashTable settings = bn_htInit();
    i32 width = 800, height = 600;

    bn_htAppend(&settings, "width", &width, arena); // literal keys via macros
    bn_hashTableAppend(&settings, strLit("height"), &height, arena);

    i32* found = bn_htGet(&settings, "width");
    if (found != NULL) {
        *found = 1920; // values are stored by pointer
    }
    assert(bn_htGet(&settings, "missing") == NULL);

    bn_hashTableFree(&settings, arena);
}
#endif

typedef struct {
    String key;
    u64 hash;
    void* value;
} BN_HashTableEntry;

typedef struct {
    BN_HashTableEntry* items;
    usize length;
    usize capacity;
} BN_HashTable;

// clang-format off
#ifndef BN_HASH_TABLE_INITIAL_CAPACITY
    #define BN_HASH_TABLE_INITIAL_CAPACITY 256
#endif

#if !defined(bn_htInit)
    #define bn_htInit() {.items = NULL, .length = 0, .capacity = 0}
#endif
// clang-format on

void bn_hashTableReserve(
    BN_HashTable* table, usize expected_capacity, BN_Allocator* allocator
);
void bn_hashTableFree(BN_HashTable* table, BN_Allocator* allocator);
usize bn_hashTableLinearProbe(BN_HashTable* table, String key);
void* bn_hashTableGet(BN_HashTable* table, String key);
void bn_hashTableAppend(
    BN_HashTable* table, String key, void* value, BN_Allocator* allocator
);

// clang-format off
#if !defined(bn_htAppend)
    #define bn_htAppend(ht, key, value, allocator)                             \
        bn_hashTableAppend(ht, strLit(key), (void*)value, (allocator))
#endif

#if !defined(bn_htGet)
    #define bn_htGet(ht, key) bn_hashTableGet(ht, strLit(key))
#endif
// clang-format on

typedef enum {
    BN_FileMode_Read,
    BN_FileMode_Write,
    BN_FileMode_Append,
    BN_FileMode_ReadBinary,
    BN_FileMode_WriteBinary,
    BN_FileMode_AppendBinary,
} BN_FileMode;

FILE* bn_fileOpen(String path, BN_FileMode mode);
void bn_fileClose(FILE* file);

b8 bn_mkdir(String path, b8 recursive);
b8 bn_remove(String path, b8 recursive);
b8 bn_symlink(String target, String link_path);
b8 bn_copyFile(String dst, String src);
b8 bn_copyDir(String dst, String src, b8 recursive);

String* bn_strAlloc(const char* ptr, usize length, BN_Allocator* alloc);
String* bn_strClone(String src, BN_Allocator* alloc);

#if 0 // Example
void str_splitExample(BN_Allocator* arena) {
    bn_array(String) parts = bn_strSplit(strLit("a,b,c"), ',', arena);

    assert(bn_arrayLength(parts) == 3);
    bn_logInfof("%.*s", strFmt(parts[1])); // "b"

    bn_arrayFree(parts);
}
#endif

bn_array(String) bn_strSplit(String str, char sep, BN_Allocator* alloc);

#if 0 // Example
void processExample(BN_Allocator* arena) {
    bn_runCmd(strLit("sudo dnf install -y stow"), arena);

    String ls[] = {strLit("ls"), strLit("-la")};
    BN_ProcessDesc desc = {0};
    desc.command = ls;
    desc.command_length = bn_staticArrayLength(ls);
    desc.std_out = bn_fileOpen(strLit("out.txt"), BN_FileMode_WriteBinary);

    BN_Process process = {0};
    if (bn_processStart(&desc, &process, arena)) {
        BN_ProcessState state = bn_processWait(&process);
        if (!state.success) {
            bn_logErrorf("exited with %d", state.exit_code);
        }
        if (desc.std_out != NULL) {
            bn_fileClose(desc.std_out);
        }
    }
}
#endif

// based on odin os implamentation
typedef struct {
    String* command;
    isize command_length;
    FILE *std_in, *std_out, *std_err;
    String working_dir;
} BN_ProcessDesc;

typedef struct {
    i32 exit_code;
    b8 success, signaled;
} BN_ProcessState;

typedef struct {
#if defined(BN_PLATFORM_WINDOWS)
    void* handle; // HANDLE
#else
    i32 pid;
#endif
    b8 running;
} BN_Process;

b8 bn_processStart(
    const BN_ProcessDesc* desc, BN_Process* process, BN_Allocator* alloc
);
BN_ProcessState bn_processWait(BN_Process* process);
void bn_runCmd(String cmd, BN_Allocator* alloc);

// clang-format off
#if !defined(BN_ARCH_64_BIT)
    #if UINTPTR_MAX == 0xffffffffffffffffull
        #define BN_ARCH_64_BIT
    #endif
#endif
// clang-format on

// ----------------------------------------------------------------------------
// init BN_IMPLEMENTATION
// ----------------------------------------------------------------------------

#if defined(BN_IMPLEMENTATION)

char bn_charToLower(char c) {
    if (c >= 'A' && c <= 'Z')
        return 'a' + (c - 'A');
    return c;
}

char bn_charToUpper(char c) {
    if (c >= 'a' && c <= 'z')
        return 'A' + (c - 'a');
    return c;
}

b8 bn_charIsSpace(char c) {
    if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' ||
        c == '\v')
        return true;
    return false;
}

b8 bn_charIsDigit(char c) {
    if (c >= '0' && c <= '9')
        return true;
    return false;
}

b8 bn_strCmp(String a, String b) {
    if (a.length != b.length) {
        return false;
    }
    // if a is empty, b is also empty
    if (a.length == 0) {
        return true;
    }
    return memcmp(a.ptr, b.ptr, (usize)a.length) == 0;
}

void bn_strToLower(String* str) {
    if (!str->ptr)
        return;
    for (isize i = 0; i < str->length; i++) {
        str->ptr[i] = bn_charToLower(str->ptr[i]);
    }
}

void bn_strToUpper(String* str) {
    for (isize i = 0; i < str->length; i++) {
        str->ptr[i] = bn_charToUpper(str->ptr[i]);
    }
}

String bn_strToLowerBuf(String src, char* buf, isize cap) {
    isize n = src.length < cap - 1 ? src.length : cap - 1;
    for (isize i = 0; i < n; i++)
        buf[i] = bn_charToLower(src.ptr[i]);
    buf[n] = '\0';
    return (String){buf, n};
}

String bn_strToUpperBuf(String src, char* buf, isize cap) {
    isize n = src.length < cap - 1 ? src.length : cap - 1;
    for (isize i = 0; i < n; i++)
        buf[i] = bn_charToUpper(src.ptr[i]);
    buf[n] = '\0';
    return (String){buf, n};
}

bn_array(String) bn_strSplit(String str, char sep, BN_Allocator* alloc) {
    isize count = 1;
    for (isize i = 0; i < str.length; i++) {
        if (str.ptr[i] == sep) {
            count++;
        }
    }

    bn_array(String) parts = NULL;
    bn_arrayInitReserve(parts, alloc, (usize)count);

    isize start = 0;
    for (isize i = 0; i <= str.length; i++) {
        if (i == str.length || str.ptr[i] == sep) {
            bn_arrayAppend(parts, ((String){str.ptr + start, i - start}));
            start = i + 1;
        }
    }

    return parts;
}

// clang-format off
#if !defined(BN_ANSI_ESC)
    #define BN_ANSI_ESC "\e"
// #define BN_ANSI_ESC "\x1b"
#endif
#if !defined(BN_ANSI_CSI)
    #define BN_ANSI_CSI BN_ANSI_ESC "["
#endif
#if !defined(BN_ANSI_OSC)
    #define BN_ANSI_OSC BN_ANSI_ESC "]"
#endif
#if !defined(BN_ANSI_SGR)
    #define BN_ANSI_SGR "m"
#endif

#if !defined(BN_ANSI_RESET)
    #define BN_ANSI_RESET BN_ANSI_CSI "0" BN_ANSI_SGR
#endif
#if !defined(BN_ANSI_DARK_GREY)
    #define BN_ANSI_DARK_GREY BN_ANSI_CSI "90" BN_ANSI_SGR
#endif
#if !defined(BN_ANSI_YELLOW)
    #define BN_ANSI_YELLOW BN_ANSI_CSI "33" BN_ANSI_SGR
#endif
#if !defined(BN_ANSI_RED)
    #define BN_ANSI_RED BN_ANSI_CSI "31" BN_ANSI_SGR
#endif
#if !defined(BN_ANSI_PURPLE)
    #define BN_ANSI_PURPLE BN_ANSI_CSI "35" BN_ANSI_SGR
#endif
// clang-format on

static b8 bn_isTerminalCached = -1;

static b8 bn_logTerminalColors(void) {
    if (bn_isTerminalCached < 0) {
        bn_isTerminalCached = BN_IS_TERMINAL(stderr) ? 1 : 0;
    }
    return bn_isTerminalCached;
}

void bn_defaultLogHandler(BN_LogOpts opts, const char* fmt, va_list args) {
    if (opts.level < bn_default_log_level)
        return;

    if (opts.level > BN_LogLevel_Panic)
        return;

    static const char* const level_tags[] = {
        "DEBUG", "INFO ", "WARN ", "ERROR", "PANIC",
    };
    static const char* const level_colors[] = {
        BN_ANSI_DARK_GREY, BN_ANSI_RESET,  BN_ANSI_YELLOW,
        BN_ANSI_RED,       BN_ANSI_PURPLE,
    };

    fprintf(
        stderr, "%s[%s]%s ",
        opts.terminal_colors ? level_colors[opts.level] : "",
        level_tags[opts.level], opts.terminal_colors ? BN_ANSI_RESET : ""
    );

    vfprintf(stderr, fmt, args);
    fprintf(stderr, "\r\n");

    if (opts.level == BN_LogLevel_Panic) {
        exit(1);
    }
}

void bn_log(BN_LogLevel level, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);

    if (bn_logHandler != NULL) {
        bn_logHandler(
            (BN_LogOpts){
                .level = level,
                .terminal_colors = bn_logTerminalColors(),
            },
            fmt, args
        );
    } else {
        bn_defaultLogHandler(
            (BN_LogOpts){
                .level = level,
                .terminal_colors = bn_logTerminalColors(),
            },
            fmt, args
        );
    }

    va_end(args);
}

#if defined(BN_PLATFORM_WINDOWS)

static void bn_printLastWindowsError(const char* contextMessage) {
    DWORD error_message_id = GetLastError();
    if (error_message_id == 0) {
        return; // No error occurred
    }

    LPSTR message_buffer = NULL;

    size_t size = FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
            FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL, error_message_id, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPSTR)&message_buffer, 0, NULL
    );

    if (size > 0) {
        bn_logErrorf(
            "%s Error %lu: %s", contextMessage, error_message_id, message_buffer
        );
    } else {
        bn_logErrorf(
            "%s Error %lu (Failed to format message)\n", contextMessage,
            error_message_id
        );
    }

    LocalFree(message_buffer);
}

usize bn_platformGetPageSize(void) {
    SYSTEM_INFO sysinfo = {};
    GetSystemInfo(&sysinfo);

    return sysinfo.dwPageSize;
}

void* bn_platformMemReserve(usize size) {
    return VirtualAlloc(NULL, size, MEM_RESERVE, PAGE_READWRITE);
}

b8 bn_platformMemCommit(void* ptr, usize size) {
    void* ret = VirtualAlloc(ptr, size, MEM_COMMIT, PAGE_READWRITE);
    return ret != NULL;
}

b8 bn_platformMemDecommit(void* ptr, usize size) {
    b8 result = VirtualFree(ptr, size, size > 0 ? MEM_DECOMMIT : MEM_RELEASE);

    if (result <= 0) {
        bn_printLastWindowsError("Error bn_platformMemDecommit");
    }

    return result;
}

b8 bn_platformMemRelease(void* ptr, usize size) {
    (void)size;
    b8 result = VirtualFree(ptr, 0, MEM_RELEASE);

    if (result <= 0) {
        bn_printLastWindowsError("Error bn_platformMemRelease");
    }

    return result;
}

#elif defined(BN_PLATFORM_LINUX)

usize bn_platformGetPageSize(void) {
    return (usize)sysconf(_SC_PAGESIZE);
}

void* bn_platformMemReserve(usize size) {
    int flags = MAP_PRIVATE | MAP_ANONYMOUS;
#if defined(MAP_NORESERVE)
    flags |= MAP_NORESERVE;
#endif
    void* out = mmap(NULL, size, PROT_NONE, flags, -1, 0);
    if (out == MAP_FAILED) {
        return NULL;
    }
    return out;
}

b8 bn_platformMemCommit(void* ptr, usize size) {
    i32 ret = mprotect(ptr, size, PROT_READ | PROT_WRITE);
    return ret == 0;
}

b8 bn_platformMemDecommit(void* ptr, usize size) {
    i32 ret = mprotect(ptr, size, PROT_NONE);
    if (ret != 0)
        return false;
    ret = madvise(ptr, size, MADV_DONTNEED);
    return ret == 0;
}

b8 bn_platformMemRelease(void* ptr, usize size) {
    i32 ret = munmap(ptr, size);
    return ret == 0;
}

#endif

BN_Arena*
bn_initArena(usize reserve_size, usize commit_size, BN_ArenaType type) {
    assert(reserve_size > 0);
    assert(commit_size > 0);

    if (reserve_size < BN_ARENA_BASE_POS) {
        reserve_size = BN_ARENA_BASE_POS;
    }
#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    usize page_size = bn_platformGetPageSize();

    reserve_size = bn_alignPow2(reserve_size, page_size);
    commit_size = bn_alignPow2(commit_size, page_size);
    commit_size = bn_min(commit_size, reserve_size);

    BN_Arena* block = (BN_Arena*)bn_platformMemReserve(reserve_size);
    if (block == NULL) {
        return NULL;
    }

    if (!bn_platformMemCommit(block, commit_size)) {
        bn_platformMemRelease(block, reserve_size);
        return NULL;
    }
#else
    reserve_size = bn_alignPow2(reserve_size, BN_ALLOCATOR_MIN_SIZE);
    commit_size = reserve_size;

    BN_Arena* block = (BN_Arena*)malloc(reserve_size);
    assert(block != NULL);
    if (block == NULL) {
        return NULL;
    }
#endif

    block->current = block;
    block->prev = NULL;
    block->reserve_size = reserve_size;
    block->commit_size = commit_size;
    block->base_pos = 0;
    block->pos = BN_ARENA_BASE_POS;
    block->commit_pos = commit_size;
    block->max_used_pos = BN_ARENA_BASE_POS;
    block->type = type;

    return block;
}

static void bn__arenaReleaseBlock(BN_Arena* block) {
#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    b8 released = bn_platformMemRelease(block, block->reserve_size);
    (void)released;
    assert(released == true);
#else
    free(block);
#endif
}

void bn_destroyArena(BN_Arena* arena) {
    BN_Arena* block = arena->current;
    while (block != NULL) {
        BN_Arena* prev = block->prev;
        bn__arenaReleaseBlock(block);
        block = prev;
    }
}

void* bn_arenaPush(BN_Arena** arena, usize size, usize alignment, b8 non_zero) {
    if (alignment == 0) {
        alignment = BN_ALLOCATOR_ALIGN;
    }
    assert(bn_isPow2(alignment));

    BN_Arena* head = *arena;
    BN_Arena* block = head->current;

    usize pos_aligned = bn_alignPow2(block->pos, alignment);
    usize new_pos = pos_aligned + size;

    // Chain a new block when the current one is full (never moves prior data)
    if (new_pos > block->reserve_size) {
        if (head->type != BN_ArenaType_Growing) {
            return NULL;
        }

        usize need = bn_alignPow2(BN_ARENA_BASE_POS + size, alignment);
        usize block_reserve = bn_max(head->reserve_size, need);

        BN_Arena* next =
            bn_initArena(block_reserve, head->commit_size, head->type);
        if (next == NULL) {
            return NULL;
        }

        next->prev = block;
        next->base_pos = block->base_pos + block->reserve_size;
        head->current = next;
        block = next;

        pos_aligned = bn_alignPow2(block->pos, alignment);
        new_pos = pos_aligned + size;
    }

    if (new_pos > block->commit_pos) {
        usize new_commit_pos = new_pos;
        new_commit_pos += block->commit_size - 1;
        new_commit_pos -= new_commit_pos % block->commit_size;
        new_commit_pos = bn_min(new_commit_pos, block->reserve_size);

#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
        u8* mem = (u8*)block + block->commit_pos;
        usize commit_size = new_commit_pos - block->commit_pos;

        if (!bn_platformMemCommit(mem, commit_size)) {
            return NULL;
        }
#endif

        block->commit_pos = new_commit_pos;
    }

    block->pos = new_pos;

    usize prev_max_used_pos = block->max_used_pos;
    if (new_pos > prev_max_used_pos) {
        block->max_used_pos = new_pos;
    }

    u8* out = (u8*)block + pos_aligned;

    b8 new_allocation = false;
#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    new_allocation = pos_aligned >= prev_max_used_pos;
#endif

    if (!non_zero && !new_allocation) {
        memset(out, 0, size);
    }

    return out;
}

b8 bn_arenaTryExtend(
    BN_Arena** arena, void* ptr, usize old_size, usize new_size
) {
    if (ptr == NULL || new_size <= old_size) {
        return false;
    }

    BN_Arena* block = (*arena)->current;
    u8* block_end = (u8*)ptr + old_size;
    if (block_end != (u8*)block + block->pos) {
        return false;
    }

    usize block_off = (usize)((u8*)ptr - (u8*)block);
    usize new_pos = block_off + new_size;
    if (new_pos > block->reserve_size) {
        return false;
    }

    usize prev_max_used_pos = block->max_used_pos;

    if (new_pos > block->commit_pos) {
        usize new_commit_pos = new_pos;
        new_commit_pos += block->commit_size - 1;
        new_commit_pos -= new_commit_pos % block->commit_size;
        new_commit_pos = bn_min(new_commit_pos, block->reserve_size);

#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
        u8* mem = (u8*)block + block->commit_pos;
        usize commit_size = new_commit_pos - block->commit_pos;

        if (!bn_platformMemCommit(mem, commit_size)) {
            return false;
        }
#endif
        block->commit_pos = new_commit_pos;
    }

    b8 reused = true;
#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    reused = block_end < (u8*)block + prev_max_used_pos;
#endif
    if (reused) {
        memset(block_end, 0, new_size - old_size);
    }

    block->pos = new_pos;
    if (new_pos > prev_max_used_pos) {
        block->max_used_pos = new_pos;
    }

    return true;
}

usize bn_arenaPos(BN_Arena* arena) {
    BN_Arena* block = arena->current;
    return block->base_pos + block->pos;
}

void bn_arenaPop(BN_Arena* arena, usize size) {
    usize pos = bn_arenaPos(arena);
    usize target = pos > size ? pos - size : BN_ARENA_BASE_POS;
    bn_arenaPopTo(arena, target);
}

void bn_arenaPopTo(BN_Arena* arena, usize pos) {
    if (pos < BN_ARENA_BASE_POS) {
        pos = BN_ARENA_BASE_POS;
    }

    BN_Arena* block = arena->current;
    while (block->prev != NULL && block->base_pos >= pos) {
        BN_Arena* prev = block->prev;
        bn__arenaReleaseBlock(block);
        block = prev;
    }
    arena->current = block;

    usize new_pos = pos - block->base_pos;
    if (new_pos < BN_ARENA_BASE_POS) {
        new_pos = BN_ARENA_BASE_POS;
    }
    if (new_pos > block->pos) {
        new_pos = block->pos;
    }
    block->pos = new_pos;
}

BN_TempArena bn_beginTempArena(BN_Arena* arena) {
    return (BN_TempArena){
        .arena = arena,
        .start_pos = bn_arenaPos(arena),
    };
}

void bn_endTempArena(BN_TempArena temp) {
    bn_arenaPopTo(temp.arena, temp.start_pos);
}

void* bn_heapAllocatorPush(usize size, usize alignment, b8 non_zero) {
    if (alignment == 0) {
        alignment = BN_ALLOCATOR_ALIGN;
    }
    assert(bn_isPow2(alignment));
    assert(alignment <= sizeof(void*));

    usize block_size = size + sizeof(usize);
#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    usize page_size = bn_platformGetPageSize();
    block_size = bn_alignPow2(block_size, page_size);
    u8* base = (u8*)bn_platformMemReserve(block_size);
    assert(base != NULL);

    if (!bn_platformMemCommit(base, block_size)) {
        bn_platformMemRelease(base, block_size);
        return NULL;
    }
#else
    block_size = bn_alignPow2(block_size, BN_ALLOCATOR_MIN_SIZE);
    u8* base = (u8*)malloc(block_size);
    assert(base != NULL);
#endif

    *(usize*)base = block_size;
    u8* data = base + sizeof(usize);

    b8 needs_zero = !non_zero;
#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    needs_zero = false;
#endif

    if (needs_zero) {
        memset(data, 0, size);
    }

    return data;
}

void bn_heapAllocatorFree(void* data, usize size) {
    (void)size;
    if (data == NULL) {
        return;
    }

    u8* base = (u8*)data - sizeof(usize);
    usize block_size = *(usize*)base;

#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    bn_platformMemRelease(base, block_size);
#else
    free(base);
#endif
}

BN_Allocator bn_initAllocator(BN_AllocatorInitParams params) {
    BN_Allocator alloc = {};
    alloc.type = params.type;

    switch (params.type) {
    case BN_AllocatorType_ArenaStatic:
        alloc.data = bn_initArena(
            params.reserve_size, params.commit_size, BN_ArentaType_Static
        );
        break;
    case BN_AllocatorType_ArenaGrowing:
        if (params.reserve_size <= 0) {
            params.reserve_size = BN_ALLOCATOR_MIN_SIZE;
        }
        if (params.commit_size <= 0) {
            params.commit_size = BN_ALLOCATOR_MIN_SIZE;
        }

        alloc.data = bn_initArena(
            params.reserve_size, params.commit_size, BN_ArenaType_Growing
        );
        break;
    case BN_AllocatorType_TempAllocator:
        if (params.reserve_size <= 0) {
            params.reserve_size = BN_ALLOCATOR_MIN_SIZE;
        }
        if (params.commit_size <= 0) {
            params.commit_size = BN_ALLOCATOR_MIN_SIZE;
        }

        alloc.data = bn_initArena(
            params.reserve_size, params.commit_size, BN_ArenaType_Growing
        );
        alloc._temp = bn_beginTempArena((BN_Arena*)alloc.data);
        break;
    case BN_AllocatorType_HeapAllocator:
    default:
        alloc.data = NULL;
        alloc.size = 0;
        break;
    }

    return alloc;
}

void bn_destroyAllocator(BN_Allocator* alloc) {
    switch (alloc->type) {
    case BN_AllocatorType_ArenaStatic:
    case BN_AllocatorType_ArenaGrowing:
        bn_destroyArena((BN_Arena*)alloc->data);
        break;
    case BN_AllocatorType_TempAllocator:
        bn_endTempArena(alloc->_temp);
        bn_destroyArena((BN_Arena*)alloc->data);
        break;
    case BN_AllocatorType_HeapAllocator:
    default:
        break;
    }
}

void* bn_allocatorPush(BN_AllocatorParams params, BN_Allocator* alloc) {
    alloc->size = params.size;

    switch (alloc->type) {
    case BN_AllocatorType_ArenaStatic:
    case BN_AllocatorType_ArenaGrowing: {
        return bn_arenaPush(
            (BN_Arena**)&alloc->data, params.size, params.alignment,
            params.non_zero
        );
    }
    case BN_AllocatorType_TempAllocator: {
        void* mem = bn_arenaPush(
            (BN_Arena**)&alloc->_temp.arena, params.size, params.alignment,
            params.non_zero
        );
        alloc->data = alloc->_temp.arena;
        return mem;
    }
    case BN_AllocatorType_HeapAllocator:
    default:
        return bn_heapAllocatorPush(
            params.size, params.alignment, params.non_zero
        );
    }
}

void bn_allocatorFree(BN_Allocator* alloc, void* data) {
    switch (alloc->type) {
    case BN_AllocatorType_ArenaStatic:
    case BN_AllocatorType_ArenaGrowing:
    case BN_AllocatorType_TempAllocator:
        break;
    case BN_AllocatorType_HeapAllocator:
    default:
        bn_heapAllocatorFree(data, alloc->size);
        alloc->size = 0;
        break;
    }
}

void bn_allocatorFreeAll(BN_Allocator* alloc) {
    switch (alloc->type) {
    case BN_AllocatorType_ArenaStatic:
    case BN_AllocatorType_ArenaGrowing:
        bn_arenaPopTo((BN_Arena*)alloc->data, BN_ARENA_BASE_POS);
        break;
    case BN_AllocatorType_TempAllocator:
        bn_endTempArena(alloc->_temp);
        alloc->_temp = bn_beginTempArena((BN_Arena*)alloc->data);
        break;
    case BN_AllocatorType_HeapAllocator:
    default:
        break;
    }
    alloc->size = 0;
}

void* bn__arraySetCapacity(void* array, usize capacity, usize element_size) {
    BN_arrayHeader* old_header = BN_ARRAY_HEADER(array);

    assert(element_size > 0);

    if (capacity == old_header->capacity) {
        return array;
    }

    if (capacity > old_header->capacity) {
        BN_Allocator* a = old_header->allocator;
        usize old_block =
            sizeof(BN_arrayHeader) + element_size * old_header->capacity;
        usize new_block = sizeof(BN_arrayHeader) + element_size * capacity;
        b8 extended = false;

        switch (a->type) {
        case BN_AllocatorType_ArenaStatic:
        case BN_AllocatorType_ArenaGrowing:
            extended = bn_arenaTryExtend(
                (BN_Arena**)&a->data, old_header, old_block, new_block
            );
            break;
        case BN_AllocatorType_TempAllocator:
            extended = bn_arenaTryExtend(
                (BN_Arena**)&a->_temp.arena, old_header, old_block, new_block
            );
            a->data = a->_temp.arena;
            break;
        case BN_AllocatorType_HeapAllocator:
        default:
            break;
        }

        if (extended) {
            old_header->capacity = capacity;
            return array;
        }
    }

    if (capacity < old_header->length) {
        old_header->length = capacity;
    }

    usize copy_size =
        sizeof(BN_arrayHeader) + element_size * old_header->length;

    BN_arrayHeader* new_header = (BN_arrayHeader*)bn_allocatorPush(
        (BN_AllocatorParams){
            .size = sizeof(BN_arrayHeader) + element_size * capacity,
            .non_zero = false,
        },
        old_header->allocator
    );
    assert(new_header != NULL);
    if (new_header == NULL) {
        return array;
    }

    memcpy(new_header, old_header, copy_size);
    new_header->allocator = old_header->allocator;
    new_header->length = old_header->length;
    new_header->capacity = capacity;

    bn_allocatorFree(old_header->allocator, old_header);
    return new_header + 1;
}

void bn_stringBuilderAppendf(
    BN_stringBuilder* builder, BN_Allocator* allocator, const char* fmt, ...
) {
    va_list args;

    va_start(args, fmt);
    int n = vsnprintf(NULL, 0, fmt, args);
    va_end(args);

    assert(n >= 0);

    usize required = (usize)n + 1;
    if (*builder == NULL) {
        bn_arrayInitReserve(*builder, allocator, required);
    } else if (
        bn_arrayCapacity(*builder) < bn_arrayLength(*builder) + required
    ) {
        bn_arrayReserve(*builder, bn_arrayLength(*builder) + required);
    }

    char* dest = *builder + bn_arrayLength(*builder);

    va_start(args, fmt);
    vsnprintf(dest, (usize)n + 1, fmt, args);
    va_end(args);

    bn_arrayLength(*builder) += (usize)n;
}

String bn_stringBuilderToString(BN_stringBuilder* builder) {
    String out = {0};
    if (*builder != NULL) {
        out.ptr = *builder;
        out.length = bn_arrayLength(*builder);
    }
    return out;
}

static u32 const bn__crc32Table[256] = {
    0x00000000, 0x77073096, 0xee0e612c, 0x990951ba, 0x076dc419, 0x706af48f,
    0xe963a535, 0x9e6495a3, 0x0edb8832, 0x79dcb8a4, 0xe0d5e91e, 0x97d2d988,
    0x09b64c2b, 0x7eb17cbd, 0xe7b82d07, 0x90bf1d91, 0x1db71064, 0x6ab020f2,
    0xf3b97148, 0x84be41de, 0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7,
    0x136c9856, 0x646ba8c0, 0xfd62f97a, 0x8a65c9ec, 0x14015c4f, 0x63066cd9,
    0xfa0f3d63, 0x8d080df5, 0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
    0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b, 0x35b5a8fa, 0x42b2986c,
    0xdbbbc9d6, 0xacbcf940, 0x32d86ce3, 0x45df5c75, 0xdcd60dcf, 0xabd13d59,
    0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116, 0x21b4f4b5, 0x56b3c423,
    0xcfba9599, 0xb8bda50f, 0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924,
    0x2f6f7c87, 0x58684c11, 0xc1611dab, 0xb6662d3d, 0x76dc4190, 0x01db7106,
    0x98d220bc, 0xefd5102a, 0x71b18589, 0x06b6b51f, 0x9fbfe4a5, 0xe8b8d433,
    0x7807c9a2, 0x0f00f934, 0x9609a88e, 0xe10e9818, 0x7f6a0dbb, 0x086d3d2d,
    0x91646c97, 0xe6635c01, 0x6b6b51f4, 0x1c6c6162, 0x856530d8, 0xf262004e,
    0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457, 0x65b0d9c6, 0x12b7e950,
    0x8bbeb8ea, 0xfcb9887c, 0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65,
    0x4db26158, 0x3ab551ce, 0xa3bc0074, 0xd4bb30e2, 0x4adfa541, 0x3dd895d7,
    0xa4d1c46d, 0xd3d6f4fb, 0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
    0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9, 0x5005713c, 0x270241aa,
    0xbe0b1010, 0xc90c2086, 0x5768b525, 0x206f85b3, 0xb966d409, 0xce61e49f,
    0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4, 0x59b33d17, 0x2eb40d81,
    0xb7bd5c3b, 0xc0ba6cad, 0xedb88320, 0x9abfb3b6, 0x03b6e20c, 0x74b1d29a,
    0xead54739, 0x9dd277af, 0x04db2615, 0x73dc1683, 0xe3630b12, 0x94643b84,
    0x0d6d6a3e, 0x7a6a5aa8, 0xe40ecf0b, 0x9309ff9d, 0x0a00ae27, 0x7d079eb1,
    0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe, 0xf762575d, 0x806567cb,
    0x196c3671, 0x6e6b06e7, 0xfed41b76, 0x89d32be0, 0x10da7a5a, 0x67dd4acc,
    0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5, 0xd6d6a3e8, 0xa1d1937e,
    0x38d8c2c4, 0x4fdff252, 0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b,
    0xd80d2bda, 0xaf0a1b4c, 0x36034af6, 0x41047a60, 0xdf60efc3, 0xa867df55,
    0x316e8eef, 0x4669be79, 0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
    0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f, 0xc5ba3bbe, 0xb2bd0b28,
    0x2bb45a92, 0x5cb36a04, 0xc2d7ffa7, 0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d,
    0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x026d930a, 0x9c0906a9, 0xeb0e363f,
    0x72076785, 0x05005713, 0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0x0cb61b38,
    0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7, 0x0bdbdf21, 0x86d3d2d4, 0xf1d4e242,
    0x68ddb3f8, 0x1fda836e, 0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
    0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c, 0x8f659eff, 0xf862ae69,
    0x616bffd3, 0x166ccf45, 0xa00ae278, 0xd70dd2ee, 0x4e048354, 0x3903b3c2,
    0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db, 0xaed16a4a, 0xd9d65adc,
    0x40df0b66, 0x37d83bf0, 0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9,
    0xbdbdf21c, 0xcabac28a, 0x53b39330, 0x24b4a3a6, 0xbad03605, 0xcdd70693,
    0x54de5729, 0x23d967bf, 0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
    0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d,
};

static u64 const bn__crc64Table[256] = {
    0x0000000000000000ull, 0x42f0e1eba9ea3693ull, 0x85e1c3d753d46d26ull,
    0xc711223cfa3e5bb5ull, 0x493366450e42ecdfull, 0x0bc387aea7a8da4cull,
    0xccd2a5925d9681f9ull, 0x8e224479f47cb76aull, 0x9266cc8a1c85d9beull,
    0xd0962d61b56fef2dull, 0x17870f5d4f51b498ull, 0x5577eeb6e6bb820bull,
    0xdb55aacf12c73561ull, 0x99a54b24bb2d03f2ull, 0x5eb4691841135847ull,
    0x1c4488f3e8f96ed4ull, 0x663d78ff90e185efull, 0x24cd9914390bb37cull,
    0xe3dcbb28c335e8c9ull, 0xa12c5ac36adfde5aull, 0x2f0e1eba9ea36930ull,
    0x6dfeff5137495fa3ull, 0xaaefdd6dcd770416ull, 0xe81f3c86649d3285ull,
    0xf45bb4758c645c51ull, 0xb6ab559e258e6ac2ull, 0x71ba77a2dfb03177ull,
    0x334a9649765a07e4ull, 0xbd68d2308226b08eull, 0xff9833db2bcc861dull,
    0x388911e7d1f2dda8ull, 0x7a79f00c7818eb3bull, 0xcc7af1ff21c30bdeull,
    0x8e8a101488293d4dull, 0x499b3228721766f8ull, 0x0b6bd3c3dbfd506bull,
    0x854997ba2f81e701ull, 0xc7b97651866bd192ull, 0x00a8546d7c558a27ull,
    0x4258b586d5bfbcb4ull, 0x5e1c3d753d46d260ull, 0x1cecdc9e94ace4f3ull,
    0xdbfdfea26e92bf46ull, 0x990d1f49c77889d5ull, 0x172f5b3033043ebfull,
    0x55dfbadb9aee082cull, 0x92ce98e760d05399ull, 0xd03e790cc93a650aull,
    0xaa478900b1228e31ull, 0xe8b768eb18c8b8a2ull, 0x2fa64ad7e2f6e317ull,
    0x6d56ab3c4b1cd584ull, 0xe374ef45bf6062eeull, 0xa1840eae168a547dull,
    0x66952c92ecb40fc8ull, 0x2465cd79455e395bull, 0x3821458aada7578full,
    0x7ad1a461044d611cull, 0xbdc0865dfe733aa9ull, 0xff3067b657990c3aull,
    0x711223cfa3e5bb50ull, 0x33e2c2240a0f8dc3ull, 0xf4f3e018f031d676ull,
    0xb60301f359dbe0e5ull, 0xda050215ea6c212full, 0x98f5e3fe438617bcull,
    0x5fe4c1c2b9b84c09ull, 0x1d14202910527a9aull, 0x93366450e42ecdf0ull,
    0xd1c685bb4dc4fb63ull, 0x16d7a787b7faa0d6ull, 0x5427466c1e109645ull,
    0x4863ce9ff6e9f891ull, 0x0a932f745f03ce02ull, 0xcd820d48a53d95b7ull,
    0x8f72eca30cd7a324ull, 0x0150a8daf8ab144eull, 0x43a04931514122ddull,
    0x84b16b0dab7f7968ull, 0xc6418ae602954ffbull, 0xbc387aea7a8da4c0ull,
    0xfec89b01d3679253ull, 0x39d9b93d2959c9e6ull, 0x7b2958d680b3ff75ull,
    0xf50b1caf74cf481full, 0xb7fbfd44dd257e8cull, 0x70eadf78271b2539ull,
    0x321a3e938ef113aaull, 0x2e5eb66066087d7eull, 0x6cae578bcfe24bedull,
    0xabbf75b735dc1058ull, 0xe94f945c9c3626cbull, 0x676dd025684a91a1ull,
    0x259d31cec1a0a732ull, 0xe28c13f23b9efc87ull, 0xa07cf2199274ca14ull,
    0x167ff3eacbaf2af1ull, 0x548f120162451c62ull, 0x939e303d987b47d7ull,
    0xd16ed1d631917144ull, 0x5f4c95afc5edc62eull, 0x1dbc74446c07f0bdull,
    0xdaad56789639ab08ull, 0x985db7933fd39d9bull, 0x84193f60d72af34full,
    0xc6e9de8b7ec0c5dcull, 0x01f8fcb784fe9e69ull, 0x43081d5c2d14a8faull,
    0xcd2a5925d9681f90ull, 0x8fdab8ce70822903ull, 0x48cb9af28abc72b6ull,
    0x0a3b7b1923564425ull, 0x70428b155b4eaf1eull, 0x32b26afef2a4998dull,
    0xf5a348c2089ac238ull, 0xb753a929a170f4abull, 0x3971ed50550c43c1ull,
    0x7b810cbbfce67552ull, 0xbc902e8706d82ee7ull, 0xfe60cf6caf321874ull,
    0xe224479f47cb76a0ull, 0xa0d4a674ee214033ull, 0x67c58448141f1b86ull,
    0x253565a3bdf52d15ull, 0xab1721da49899a7full, 0xe9e7c031e063acecull,
    0x2ef6e20d1a5df759ull, 0x6c0603e6b3b7c1caull, 0xf6fae5c07d3274cdull,
    0xb40a042bd4d8425eull, 0x731b26172ee619ebull, 0x31ebc7fc870c2f78ull,
    0xbfc9838573709812ull, 0xfd39626eda9aae81ull, 0x3a28405220a4f534ull,
    0x78d8a1b9894ec3a7ull, 0x649c294a61b7ad73ull, 0x266cc8a1c85d9be0ull,
    0xe17dea9d3263c055ull, 0xa38d0b769b89f6c6ull, 0x2daf4f0f6ff541acull,
    0x6f5faee4c61f773full, 0xa84e8cd83c212c8aull, 0xeabe6d3395cb1a19ull,
    0x90c79d3fedd3f122ull, 0xd2377cd44439c7b1ull, 0x15265ee8be079c04ull,
    0x57d6bf0317edaa97ull, 0xd9f4fb7ae3911dfdull, 0x9b041a914a7b2b6eull,
    0x5c1538adb04570dbull, 0x1ee5d94619af4648ull, 0x02a151b5f156289cull,
    0x4051b05e58bc1e0full, 0x87409262a28245baull, 0xc5b073890b687329ull,
    0x4b9237f0ff14c443ull, 0x0962d61b56fef2d0ull, 0xce73f427acc0a965ull,
    0x8c8315cc052a9ff6ull, 0x3a80143f5cf17f13ull, 0x7870f5d4f51b4980ull,
    0xbf61d7e80f251235ull, 0xfd913603a6cf24a6ull, 0x73b3727a52b393ccull,
    0x31439391fb59a55full, 0xf652b1ad0167feeaull, 0xb4a25046a88dc879ull,
    0xa8e6d8b54074a6adull, 0xea16395ee99e903eull, 0x2d071b6213a0cb8bull,
    0x6ff7fa89ba4afd18ull, 0xe1d5bef04e364a72ull, 0xa3255f1be7dc7ce1ull,
    0x64347d271de22754ull, 0x26c49cccb40811c7ull, 0x5cbd6cc0cc10fafcull,
    0x1e4d8d2b65facc6full, 0xd95caf179fc497daull, 0x9bac4efc362ea149ull,
    0x158e0a85c2521623ull, 0x577eeb6e6bb820b0ull, 0x906fc95291867b05ull,
    0xd29f28b9386c4d96ull, 0xcedba04ad0952342ull, 0x8c2b41a1797f15d1ull,
    0x4b3a639d83414e64ull, 0x09ca82762aab78f7ull, 0x87e8c60fded7cf9dull,
    0xc51827e4773df90eull, 0x020905d88d03a2bbull, 0x40f9e43324e99428ull,
    0x2cffe7d5975e55e2ull, 0x6e0f063e3eb46371ull, 0xa91e2402c48a38c4ull,
    0xebeec5e96d600e57ull, 0x65cc8190991cb93dull, 0x273c607b30f68faeull,
    0xe02d4247cac8d41bull, 0xa2dda3ac6322e288ull, 0xbe992b5f8bdb8c5cull,
    0xfc69cab42231bacfull, 0x3b78e888d80fe17aull, 0x7988096371e5d7e9ull,
    0xf7aa4d1a85996083ull, 0xb55aacf12c735610ull, 0x724b8ecdd64d0da5ull,
    0x30bb6f267fa73b36ull, 0x4ac29f2a07bfd00dull, 0x08327ec1ae55e69eull,
    0xcf235cfd546bbd2bull, 0x8dd3bd16fd818bb8ull, 0x03f1f96f09fd3cd2ull,
    0x41011884a0170a41ull, 0x86103ab85a2951f4ull, 0xc4e0db53f3c36767ull,
    0xd8a453a01b3a09b3ull, 0x9a54b24bb2d03f20ull, 0x5d45907748ee6495ull,
    0x1fb5719ce1045206ull, 0x919735e51578e56cull, 0xd367d40ebc92d3ffull,
    0x1476f63246ac884aull, 0x568617d9ef46bed9ull, 0xe085162ab69d5e3cull,
    0xa275f7c11f7768afull, 0x6564d5fde549331aull, 0x279434164ca30589ull,
    0xa9b6706fb8dfb2e3ull, 0xeb46918411358470ull, 0x2c57b3b8eb0bdfc5ull,
    0x6ea7525342e1e956ull, 0x72e3daa0aa188782ull, 0x30133b4b03f2b111ull,
    0xf7021977f9cceaa4ull, 0xb5f2f89c5026dc37ull, 0x3bd0bce5a45a6b5dull,
    0x79205d0e0db05dceull, 0xbe317f32f78e067bull, 0xfcc19ed95e6430e8ull,
    0x86b86ed5267cdbd3ull, 0xc4488f3e8f96ed40ull, 0x0359ad0275a8b6f5ull,
    0x41a94ce9dc428066ull, 0xcf8b0890283e370cull, 0x8d7be97b81d4019full,
    0x4a6acb477bea5a2aull, 0x089a2aacd2006cb9ull, 0x14dea25f3af9026dull,
    0x562e43b4931334feull, 0x913f6188692d6f4bull, 0xd3cf8063c0c759d8ull,
    0x5dedc41a34bbeeb2ull, 0x1f1d25f19d51d821ull, 0xd80c07cd676f8394ull,
    0x9afce626ce85b507ull,
};

u32 bn_adler32(void const* data, usize len) {
    u32 const modAdler = 65521;
    u32 a = 1, b = 0;
    usize blockLen = len % 5552;
    u8 const* bytes = (u8 const*)data;

    while (len) {
        usize i = 0;
        for (; i + 7 < blockLen; i += 8) {
            a += bytes[0], b += a;
            a += bytes[1], b += a;
            a += bytes[2], b += a;
            a += bytes[3], b += a;
            a += bytes[4], b += a;
            a += bytes[5], b += a;
            a += bytes[6], b += a;
            a += bytes[7], b += a;

            bytes += 8;
        }
        for (; i < blockLen; i++) {
            a += *bytes++, b += a;
        }

        a %= modAdler, b %= modAdler;
        len -= blockLen;
        blockLen = 5552;
    }

    return (b << 16) | a;
}

u32 bn_crc32(void const* data, usize len) {
    u32 result = ~(u32)0;
    u8 const* c = (u8 const*)data;

    for (usize i = 0; i < len; i++) {
        result = (result >> 8) ^ bn__crc32Table[(result ^ c[i]) & 0xff];
    }

    return ~result;
}

u64 bn_crc64(void const* data, usize len) {
    u64 result = ~(u64)0;
    u8 const* c = (u8 const*)data;

    for (usize i = 0; i < len; i++) {
        result = (result >> 8) ^ bn__crc64Table[(result ^ c[i]) & 0xff];
    }

    return ~result;
}

u32 bn_fnv32(void const* data, usize len) {
    u32 h = 0x811c9dc5;
    u8 const* c = (u8 const*)data;

    for (usize i = 0; i < len; i++) {
        h = (h * 0x01000193) ^ c[i];
    }

    return h;
}

u64 bn_fnv64(void const* data, usize len) {
    u64 h = 0xcbf29ce484222325ull;
    u8 const* c = (u8 const*)data;

    for (usize i = 0; i < len; i++) {
        h = (h * 0x100000001b3ull) ^ c[i];
    }

    return h;
}

u32 bn_fnv32a(void const* data, usize len) {
    u32 h = 0x811c9dc5;
    u8 const* c = (u8 const*)data;

    for (usize i = 0; i < len; i++) {
        h = (h ^ c[i]) * 0x01000193;
    }

    return h;
}

u64 bn_fnv64a(void const* data, usize len) {
    u64 h = 0xcbf29ce484222325ull;
    u8 const* c = (u8 const*)data;

    for (usize i = 0; i < len; i++) {
        h = (h ^ c[i]) * 0x100000001b3ull;
    }

    return h;
}

u32 bn_murmur32(void const* data, usize len) {
    return bn_murmur32Seed(data, len, 0x9747b28c);
}

u64 bn_murmur64(void const* data, usize len) {
    return bn_murmur64Seed(data, len, 0x9747b28c);
}

u32 bn_murmur32Seed(void const* data, usize len, u32 seed) {
    u32 const c1 = 0xcc9e2d51;
    u32 const c2 = 0x1b873593;
    u32 const r1 = 15;
    u32 const r2 = 13;
    u32 const m = 5;
    u32 const n = 0xe6546b64;

    usize nblocks = len / 4;
    u32 hash = seed, k1 = 0;
    u8 const* bytes = (u8 const*)data;
    u8 const* tail = bytes + nblocks * 4;

    for (usize i = 0; i < nblocks; i++) {
        u32 k;
        memcpy(&k, bytes + i * 4, sizeof(k));
        k *= c1;
        k = (k << r1) | (k >> (32 - r1));
        k *= c2;

        hash ^= k;
        hash = ((hash << r2) | (hash >> (32 - r2))) * m + n;
    }

    switch (len & 3) {
    case 3:
        k1 ^= (u32)tail[2] << 16;
        /* fallthrough */
    case 2:
        k1 ^= (u32)tail[1] << 8;
        /* fallthrough */
    case 1:
        k1 ^= (u32)tail[0];

        k1 *= c1;
        k1 = (k1 << r1) | (k1 >> (32 - r1));
        k1 *= c2;
        hash ^= k1;
    }

    hash ^= (u32)len;
    hash ^= (hash >> 16);
    hash *= 0x85ebca6b;
    hash ^= (hash >> 13);
    hash *= 0xc2b2ae35;
    hash ^= (hash >> 16);

    return hash;
}

u64 bn_murmur64Seed(void const* data, usize len, u64 seed) {
    u8 const* bytes = (u8 const*)data;

#if defined(BN_ARCH_64_BIT)
    u64 const m = 0xc6a4a7935bd1e995ull;
    i32 const r = 47;

    u64 h = seed ^ ((u64)len * m);

    usize nwords = len / 8;
    for (usize i = 0; i < nwords; i++) {
        u64 k;
        memcpy(&k, bytes + i * 8, sizeof(k));

        k *= m;
        k ^= k >> r;
        k *= m;

        h ^= k;
        h *= m;
    }

    u8 const* tail = bytes + nwords * 8;
    switch (len & 7) {
    case 7:
        h ^= (u64)tail[6] << 48;
    case 6:
        h ^= (u64)tail[5] << 40;
    case 5:
        h ^= (u64)tail[4] << 32;
    case 4:
        h ^= (u64)tail[3] << 24;
    case 3:
        h ^= (u64)tail[2] << 16;
    case 2:
        h ^= (u64)tail[1] << 8;
    case 1:
        h ^= (u64)tail[0];
        h *= m;
    }

    h ^= h >> r;
    h *= m;
    h ^= h >> r;

    return h;
#else
    u32 const m = 0x5bd1e995;
    i32 const r = 24;

    u32 h1 = (u32)seed ^ (u32)len;
    u32 h2 = (u32)(seed >> 32);

    usize used = 0;
    while (len - used >= 8) {
        u32 k1, k2;
        memcpy(&k1, bytes + used, sizeof(k1));
        memcpy(&k2, bytes + used + 4, sizeof(k2));
        used += 8;

        k1 *= m;
        k1 ^= k1 >> r;
        k1 *= m;
        h1 *= m;
        h1 ^= k1;

        k2 *= m;
        k2 ^= k2 >> r;
        k2 *= m;
        h2 *= m;
        h2 ^= k2;
    }

    if (len - used >= 4) {
        u32 k1;
        memcpy(&k1, bytes + used, sizeof(k1));
        used += 4;

        k1 *= m;
        k1 ^= k1 >> r;
        k1 *= m;
        h1 *= m;
        h1 ^= k1;
    }

    u8 const* tail = bytes + used;
    switch (len - used) {
    case 3:
        h2 ^= (u32)tail[2] << 16;
        /* fallthrough */
    case 2:
        h2 ^= (u32)tail[1] << 8;
        /* fallthrough */
    case 1:
        h2 ^= (u32)tail[0];
        h2 *= m;
    }

    h1 ^= h2 >> 18;
    h1 *= m;
    h2 ^= h1 >> 22;
    h2 *= m;
    h1 ^= h2 >> 17;
    h1 *= m;
    h2 ^= h1 >> 19;
    h2 *= m;

    u64 h = h1;
    h = (h << 32) | h2;

    return h;
#endif
}

static usize
bn_hashTableProbeHashed(BN_HashTable* table, String key, u64 hash) {
    assert(table->items != NULL && table->capacity != 0);

    usize mask = table->capacity - 1;
    usize idx = (usize)hash & mask;

    while (table->items[idx].key.ptr != NULL) {
        if (table->items[idx].hash == hash) {
            String* existing = &table->items[idx].key;
            if (existing->length == key.length &&
                memcmp(existing->ptr, key.ptr, key.length) == 0) {
                return idx;
            }
        }
        idx = (idx + 1) & mask;
    }
    return idx;
}

void bn_hashTableReserve(
    BN_HashTable* table, usize expected_capacity, BN_Allocator* allocator
) {
    if (expected_capacity > table->capacity) {
        usize old_capacity = table->capacity;
        BN_HashTableEntry* old_items = table->items;

        usize new_capacity =
            (old_capacity == 0) ? BN_HASH_TABLE_INITIAL_CAPACITY : old_capacity;
        while (expected_capacity > new_capacity) {
            new_capacity *= 2;
        }
        table->capacity = new_capacity;

        table->items = (BN_HashTableEntry*)bn_allocatorPush(
            (BN_AllocatorParams){
                .size = table->capacity * sizeof(*table->items),
                .non_zero = false,
            },
            allocator
        );
        assert(table->items != NULL);

        for (usize i = 0; i < old_capacity; i++) {
            if (old_items[i].key.ptr != NULL) {
                usize idx = bn_hashTableProbeHashed(
                    table, old_items[i].key, old_items[i].hash
                );
                table->items[idx] = old_items[i];
            }
        }

        if (old_items != NULL) {
            bn_allocatorFree(allocator, old_items);
        }
    }
}

void bn_hashTableFree(BN_HashTable* table, BN_Allocator* allocator) {
    bn_allocatorFree(allocator, table->items);
    table->items = NULL;
    table->length = 0;
    table->capacity = 0;
}

usize bn_hashTableLinearProbe(BN_HashTable* table, String key) {
    u64 hash = bn_murmur64(key.ptr, key.length);
    return bn_hashTableProbeHashed(table, key, hash);
}

void* bn_hashTableGet(BN_HashTable* table, String key) {
    if (table->items == NULL || table->length == 0) {
        return NULL;
    }

    usize idx = bn_hashTableLinearProbe(table, key);
    return table->items[idx].value;
}

void bn_hashTableAppend(
    BN_HashTable* table, String key, void* value, BN_Allocator* allocator
) {
    assert(value != NULL);

    bn_hashTableReserve(table, (table->length + 1) * 2, allocator);

    u64 hash = bn_murmur64(key.ptr, key.length);
    usize idx = bn_hashTableProbeHashed(table, key, hash);

    if (table->items[idx].key.ptr == NULL) {
        table->items[idx].key = key;
        table->items[idx].hash = hash;
        table->length++;
    }
    table->items[idx].value = value;
}

// clang-format off
#if !defined(BN_MAX_PATH)
    #define BN_MAX_PATH 4096
#endif
// clang-format on

b8 bn_mkdir(String path, b8 recursive) {
    if (path.length <= 0 || path.length >= BN_MAX_PATH) {
        bn_logErrorf("Invalid path: %.*s", strFmt(path));
        return false;
    }

    char buf[BN_MAX_PATH];
    memcpy(buf, path.ptr, (usize)path.length);
    buf[path.length] = '\0';

    if (recursive) {
        for (isize i = 1; i < path.length; i++) {
#if defined(BN_PLATFORM_WINDOWS)
            b8 is_sep = buf[i] == '/' || buf[i] == '\\';
#else
            b8 is_sep = buf[i] == '/';
#endif
            if (!is_sep) {
                continue;
            }
            if (i == 2 && buf[1] == ':') {
                continue;
            }

            char sep = buf[i];
            buf[i] = '\0';
#if defined(BN_PLATFORM_WINDOWS)
            b8 created = CreateDirectoryA(buf, NULL) ||
                         GetLastError() == ERROR_ALREADY_EXISTS;
#else
            b8 created = mkdir(buf, 0755) == 0 || errno == EEXIST;
#endif
            buf[i] = sep;

            if (!created) {
                bn_logErrorf("Errors creating %s", buf);
                return false;
            }
        }
    }

#if defined(BN_PLATFORM_WINDOWS)
    if (!CreateDirectoryA(buf, NULL) &&
        GetLastError() != ERROR_ALREADY_EXISTS) {
        bn_logErrorf("Errors creating %s", buf);
        return false;
    }
#else
    if (mkdir(buf, 0755) != 0 && errno != EEXIST) {
        bn_logErrorf("Errors creating %s", buf);
        return false;
    }
#endif
    return true;
}

FILE* bn_fileOpen(String path, BN_FileMode mode) {
    char* file_mode;

    switch (mode) {
    case BN_FileMode_Read:
        file_mode = "r";
        break;
    case BN_FileMode_ReadBinary:
        file_mode = "rb";
        break;
    case BN_FileMode_Write:
        file_mode = "w";
        break;
    case BN_FileMode_WriteBinary:
        file_mode = "wb";
        break;
    case BN_FileMode_Append:
        file_mode = "a";
        break;
    case BN_FileMode_AppendBinary:
        file_mode = "ab";
        break;
    default:
        return NULL;
    }

    FILE* f_ptr;
#if defined(BN_PLATFORM_WINDOWS)
    fopen_s(&f_ptr, path.ptr, file_mode);
#else
    f_ptr = fopen(path.ptr, file_mode);
#endif

    if (f_ptr == NULL) {
        bn_logErrorf("Error opening file %s", path.ptr);
        return NULL;
    }

    return f_ptr;
}

void bn_fileClose(FILE* file) {
    fclose(file);
}

b8 bn_remove(String path, b8 recursive) {
    if (!recursive) {
        if (remove(path.ptr) != 0) {
            bn_logErrorf("Error removing %s", path.ptr);
            return false;
        }
        return true;
    }

#if defined(BN_PLATFORM_WINDOWS)
    DWORD attrs = GetFileAttributesA(path.ptr);
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        DWORD last_error = GetLastError();
        if (last_error == ERROR_FILE_NOT_FOUND ||
            last_error == ERROR_PATH_NOT_FOUND) {
            return true;
        }
        bn_printLastWindowsError("remove");
        return false;
    }

    if (!(attrs & FILE_ATTRIBUTE_DIRECTORY)) {
        if (attrs & FILE_ATTRIBUTE_READONLY) {
            SetFileAttributesA(path.ptr, FILE_ATTRIBUTE_NORMAL);
        }
        if (!DeleteFileA(path.ptr)) {
            bn_printLastWindowsError("remove");
            return false;
        }
        return true;
    }

    char pattern[BN_MAX_PATH];
    i32 n = snprintf(pattern, sizeof(pattern), "%s\\*", path.ptr);
    if (n < 0 || (usize)n >= sizeof(pattern)) {
        bn_logErrorf("Path too long: %s", path.ptr);
        return false;
    }

    b8 ok = true;
    WIN32_FIND_DATAA data;
    HANDLE find = FindFirstFileA(pattern, &data);
    if (find == INVALID_HANDLE_VALUE) {
        if (GetLastError() != ERROR_FILE_NOT_FOUND) {
            bn_printLastWindowsError("remove");
            ok = false;
        }
    } else {
        do {
            String name = {data.cFileName, (isize)strlen(data.cFileName)};
            if (bn_strCmp(name, strLit(".")) || bn_strCmp(name, strLit(".."))) {
                continue;
            }

            char child[BN_MAX_PATH];
            i32 m = snprintf(
                child, sizeof(child), "%s\\%s", path.ptr, data.cFileName
            );
            if (m < 0 || (usize)m >= sizeof(child)) {
                bn_logErrorf("Path too long: %s\\%s", path.ptr, data.cFileName);
                ok = false;
                continue;
            }
            if (!bn_remove((String){child, (isize)m}, true)) {
                ok = false;
            }
        } while (FindNextFileA(find, &data));
        FindClose(find);
    }

    if (!RemoveDirectoryA(path.ptr)) {
        bn_printLastWindowsError("remove");
        ok = false;
    }
#else
    struct stat info;
    if (lstat(path.ptr, &info) != 0) {
        if (errno == ENOENT) {
            return true;
        }
        bn_logErrorf("Error accessing %s: %s", path.ptr, strerror(errno));
        return false;
    }

    if (!S_ISDIR(info.st_mode)) {
        if (unlink(path.ptr) != 0 && errno != ENOENT) {
            bn_logErrorf("Error removing %s: %s", path.ptr, strerror(errno));
            return false;
        }
        return true;
    }

    DIR* dir = opendir(path.ptr);
    if (dir == NULL) {
        bn_logErrorf(
            "Error opening directory %s: %s", path.ptr, strerror(errno)
        );
        return false;
    }

    b8 ok = true;
    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        String name = {entry->d_name, (isize)strlen(entry->d_name)};
        if (bn_strCmp(name, strLit(".")) || bn_strCmp(name, strLit(".."))) {
            continue;
        }

        char child[BN_MAX_PATH];
        i32 n =
            snprintf(child, sizeof(child), "%s/%s", path.ptr, entry->d_name);
        if (n < 0 || (usize)n >= sizeof(child)) {
            bn_logErrorf("Path too long: %s/%s", path.ptr, entry->d_name);
            ok = false;
            continue;
        }
        if (!bn_remove((String){child, (isize)n}, true)) {
            ok = false;
        }
    }
    closedir(dir);

    if (rmdir(path.ptr) != 0 && errno != ENOENT) {
        bn_logErrorf(
            "Error removing directory %s: %s", path.ptr, strerror(errno)
        );
        ok = false;
    }
#endif

    return ok;
}

b8 bn_symlink(String target, String link_path) {
#if defined(BN_PLATFORM_WINDOWS)
#if !defined(SYMBOLIC_LINK_FLAG_DIRECTORY)
#define SYMBOLIC_LINK_FLAG_DIRECTORY 0x1
#endif

    DWORD attrs = GetFileAttributesA(target.ptr);
    DWORD flags =
        (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY))
            ? SYMBOLIC_LINK_FLAG_DIRECTORY
            : 0;

    if (!CreateSymbolicLinkA(link_path.ptr, target.ptr, flags)) {
        bn_printLastWindowsError("symlink");
        return false;
    }
    return true;
#else
    if (symlink(target.ptr, link_path.ptr) != 0) {
        bn_logErrorf(
            "Error creating symlink %s -> %s: %s", link_path.ptr, target.ptr,
            strerror(errno)
        );
        return false;
    }
    return true;
#endif
}

b8 bn_copyFile(String dst, String src) {
    FILE* in = bn_fileOpen(src, BN_FileMode_ReadBinary);
    if (in == NULL) {
        bn_logErrorf("Error opening file %s", src.ptr);
        return false;
    }

#if defined(BN_PLATFORM_WINDOWS)
    DWORD attrs = GetFileAttributesA(src.ptr);
    b8 is_dir =
        attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY);
#else
    struct stat info;
    b8 is_dir = fstat(fileno(in), &info) == 0 && S_ISDIR(info.st_mode);
#endif

    if (is_dir) {
        bn_logErrorf("Cannot copy a directory: %s", src.ptr);
        bn_fileClose(in);
        return false;
    }

    FILE* out = bn_fileOpen(dst, BN_FileMode_WriteBinary);
    if (out == NULL) {
        bn_logErrorf("Error opening file %s", dst.ptr);
        bn_fileClose(in);
        return false;
    }

    b8 ok = true;
    u8 buf[kib(64)];
    for (;;) {
        usize n = fread(buf, 1, sizeof(buf), in);
        if (n > 0) {
            usize written = fwrite(buf, 1, n, out);
            if (written != n) {
                ok = false;
                break;
            }
        }
        if (n == 0) {
            break;
        }
    }
    if (ferror(in)) {
        ok = false;
    }

    bn_fileClose(in);
    bn_fileClose(out);

    if (!ok) {
        bn_logErrorf("Error copying %s to %s", src.ptr, dst.ptr);
    }
    return ok;
}

b8 bn_copyDir(String dst, String src, b8 recursive) {
#if defined(BN_PLATFORM_WINDOWS)
    DWORD attrs = GetFileAttributesA(src.ptr);
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        bn_printLastWindowsError("copyDir");
        return false;
    }

    if (!(attrs & FILE_ATTRIBUTE_DIRECTORY)) {
        return bn_copyFile(dst, src);
    }

    if (!bn_mkdir(dst, true)) {
        return false;
    }

    char pattern[BN_MAX_PATH];
    i32 n = snprintf(pattern, sizeof(pattern), "%s\\*", src.ptr);
    if (n < 0 || (usize)n >= sizeof(pattern)) {
        bn_logErrorf("Path too long: %s", src.ptr);
        return false;
    }

    b8 ok = true;
    WIN32_FIND_DATAA data;
    HANDLE find = FindFirstFileA(pattern, &data);
    if (find == INVALID_HANDLE_VALUE) {
        if (GetLastError() != ERROR_FILE_NOT_FOUND) {
            bn_printLastWindowsError("copyDir");
            ok = false;
        }
    } else {
        do {
            String name = {data.cFileName, (isize)strlen(data.cFileName)};
            if (bn_strCmp(name, strLit(".")) || bn_strCmp(name, strLit(".."))) {
                continue;
            }

            char child_dst[BN_MAX_PATH];
            char child_src[BN_MAX_PATH];
            i32 m = snprintf(
                child_dst, sizeof(child_dst), "%s\\%s", dst.ptr, data.cFileName
            );
            i32 k = snprintf(
                child_src, sizeof(child_src), "%s\\%s", src.ptr, data.cFileName
            );
            if (m < 0 || (usize)m >= sizeof(child_dst) || k < 0 ||
                (usize)k >= sizeof(child_src)) {
                bn_logErrorf("Path too long: %s\\%s", src.ptr, data.cFileName);
                ok = false;
                continue;
            }

            if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                if (!recursive) {
                    continue;
                }
                if (!bn_copyDir(
                        (String){child_dst, (isize)m},
                        (String){child_src, (isize)k}, true
                    )) {
                    ok = false;
                }
            } else if (!bn_copyFile(
                           (String){child_dst, (isize)m},
                           (String){child_src, (isize)k}
                       )) {
                ok = false;
            }
        } while (FindNextFileA(find, &data));
        FindClose(find);
    }
#else
    struct stat info;
    if (stat(src.ptr, &info) != 0) {
        bn_logErrorf("Error accessing %s: %s", src.ptr, strerror(errno));
        return false;
    }

    if (!S_ISDIR(info.st_mode)) {
        return bn_copyFile(dst, src);
    }

    if (!bn_mkdir(dst, true)) {
        return false;
    }

    DIR* dir = opendir(src.ptr);
    if (dir == NULL) {
        bn_logErrorf(
            "Error opening directory %s: %s", src.ptr, strerror(errno)
        );
        return false;
    }

    b8 ok = true;
    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        String name = {entry->d_name, (isize)strlen(entry->d_name)};
        if (bn_strCmp(name, strLit(".")) || bn_strCmp(name, strLit(".."))) {
            continue;
        }

        char child_dst[BN_MAX_PATH];
        char child_src[BN_MAX_PATH];
        i32 m = snprintf(
            child_dst, sizeof(child_dst), "%s/%s", dst.ptr, entry->d_name
        );
        i32 n = snprintf(
            child_src, sizeof(child_src), "%s/%s", src.ptr, entry->d_name
        );
        if (m < 0 || (usize)m >= sizeof(child_dst) || n < 0 ||
            (usize)n >= sizeof(child_src)) {
            bn_logErrorf("Path too long: %s/%s", src.ptr, entry->d_name);
            ok = false;
            continue;
        }

        b8 is_dir;
        if (entry->d_type != DT_UNKNOWN) {
            is_dir = entry->d_type == DT_DIR;
        } else {
            struct stat child_info;
            is_dir = stat(child_src, &child_info) == 0 &&
                     S_ISDIR(child_info.st_mode);
        }

        if (is_dir) {
            if (!recursive) {
                continue;
            }
            if (!bn_copyDir(
                    (String){child_dst, (isize)m},
                    (String){child_src, (isize)n}, true
                )) {
                ok = false;
            }
        } else if (!bn_copyFile(
                       (String){child_dst, (isize)m},
                       (String){child_src, (isize)n}
                   )) {
            ok = false;
        }
    }
    closedir(dir);
#endif
    return ok;
}

String* bn_strAlloc(const char* ptr, usize length, BN_Allocator* alloc) {
    String* str = (String*)bn_allocatorPush(
        (BN_AllocatorParams){
            .size = sizeof(String) + length + 1, .non_zero = true
        },
        alloc
    );
    char* buf = (char*)(str + 1);
    memcpy(buf, ptr, length);
    buf[length] = '\0';
    *str = (String){buf, length};
    return str;
}

String* bn_strClone(String src, BN_Allocator* alloc) {
    return bn_strAlloc(src.ptr, src.length, alloc);
}

#if !defined(BN_PLATFORM_WINDOWS)
static char** bn__buildArgv(const BN_ProcessDesc* desc, BN_Allocator* alloc) {
    char** argv = (char**)bn_allocatorPush(
        (BN_AllocatorParams){
            .size = (usize)(desc->command_length + 1) * sizeof(char*),
            .non_zero = false,
        },
        alloc
    );
    if (argv == NULL) {
        return NULL;
    }

    for (isize i = 0; i < desc->command_length; i++) {
        String* arg =
            bn_strAlloc(desc->command[i].ptr, desc->command[i].length, alloc);
        assert(arg != NULL);
        argv[i] = arg->ptr;
    }
    argv[desc->command_length] = NULL;
    return argv;
}
#endif

b8 bn_processStart(
    const BN_ProcessDesc* desc, BN_Process* process, BN_Allocator* alloc
) {
    *process = (BN_Process){0};

    if (desc->command == NULL || desc->command_length <= 0) {
        bn_logError("process_start: empty command");
        return false;
    }

#if defined(BN_PLATFORM_WINDOWS)
    BN_stringBuilder command_line = NULL;
    for (isize i = 0; i < desc->command_length; i++) {
        if (i > 0) {
            bn_stringBuilderAppendf(&command_line, alloc, " ");
        }

        // MSVC argv quoting rules: backslashes preceding a quote double up
        usize backslashes = 0;
        b8 needs_quotes = false;
        for (isize j = 0; j < desc->command[i].length; j++) {
            char c = desc->command[i].ptr[j];
            if (c == ' ' || c == '\t' || c == '"' || c == '\\') {
                needs_quotes = true;
                break;
            }
        }

        if (!needs_quotes) {
            bn_stringBuilderAppendf(
                &command_line, alloc, "%.*s", strFmt(desc->command[i])
            );
            continue;
        }

        bn_stringBuilderAppendf(&command_line, alloc, "\"");
        for (isize j = 0; j < desc->command[i].length; j++) {
            char c = desc->command[i].ptr[j];
            if (c == '\\') {
                backslashes++;
                continue;
            }
            if (c == '"') {
                for (usize k = 0; k < backslashes * 2 + 1; k++) {
                    bn_stringBuilderAppendf(&command_line, alloc, "\\");
                }
                backslashes = 0;
            } else {
                for (usize k = 0; k < backslashes; k++) {
                    bn_stringBuilderAppendf(&command_line, alloc, "\\");
                }
                backslashes = 0;
            }
            bn_stringBuilderAppendf(&command_line, alloc, "%c", c);
        }
        for (usize k = 0; k < backslashes * 2; k++) {
            bn_stringBuilderAppendf(&command_line, alloc, "\\");
        }
        bn_stringBuilderAppendf(&command_line, alloc, "\"");
    }

    STARTUPINFOA startup_info = {0};
    startup_info.cb = sizeof(startup_info);
    PROCESS_INFORMATION process_information = {0};

    if (desc->std_in != NULL || desc->std_out != NULL ||
        desc->std_err != NULL) {
        startup_info.dwFlags = STARTF_USESTDHANDLES;
        startup_info.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
        startup_info.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
        startup_info.hStdError = GetStdHandle(STD_ERROR_HANDLE);
        if (desc->std_in != NULL) {
            startup_info.hStdInput =
                (void*)_get_osfhandle(_fileno(desc->std_in));
        }
        if (desc->std_out != NULL) {
            startup_info.hStdOutput =
                (void*)_get_osfhandle(_fileno(desc->std_out));
        }
        if (desc->std_err != NULL) {
            startup_info.hStdError =
                (void*)_get_osfhandle(_fileno(desc->std_err));
        }
    }

    char* working_dir = NULL;
    if (desc->working_dir.ptr != NULL && desc->working_dir.length > 0) {
        String* dir =
            bn_strAlloc(desc->working_dir.ptr, desc->working_dir.length, alloc);
        assert(dir != NULL);
        working_dir = dir->ptr;
    }

    String line = bn_stringBuilderToString(&command_line);
    b8 started = CreateProcessA(
        NULL, line.ptr, NULL, NULL, TRUE, 0, NULL, working_dir, &startup_info,
        &process_information
    );
    bn_arrayFree(command_line);

    if (!started) {
        bn_printLastWindowsError("process_start");
        return false;
    }

    CloseHandle(process_information.hThread);
    process->handle = process_information.hProcess;
    process->running = true;
    return true;
#else
    char** argv = bn__buildArgv(desc, alloc);
    if (argv == NULL) {
        bn_logError("process_start: out of memory");
        return false;
    }

    char* working_dir = NULL;
    if (desc->working_dir.ptr != NULL && desc->working_dir.length > 0) {
        String* dir =
            bn_strAlloc(desc->working_dir.ptr, desc->working_dir.length, alloc);
        assert(dir != NULL);
        working_dir = dir->ptr;
    }

    pid_t pid = fork();
    if (pid < 0) {
        bn_logErrorf("process_start: fork failed: %s", strerror(errno));
        return false;
    }

    if (pid == 0) {
        if (working_dir != NULL) {
            if (chdir(working_dir) != 0) {
                _exit(127);
            }
        }
        if (desc->std_in != NULL &&
            dup2(fileno(desc->std_in), STDIN_FILENO) < 0) {
            _exit(127);
        }
        if (desc->std_out != NULL &&
            dup2(fileno(desc->std_out), STDOUT_FILENO) < 0) {
            _exit(127);
        }
        if (desc->std_err != NULL &&
            dup2(fileno(desc->std_err), STDERR_FILENO) < 0) {
            _exit(127);
        }

        execvp(argv[0], argv);
        _exit(127);
    }

    process->pid = (i32)pid;
    process->running = true;
    return true;
#endif
}

BN_ProcessState bn_processWait(BN_Process* process) {
    BN_ProcessState state = {0};

    if (!process->running) {
        bn_logError("process_wait: process is not running");
        return state;
    }

#if defined(BN_PLATFORM_WINDOWS)
    DWORD wait_result = WaitForSingleObject(process->handle, INFINITE);
    if (wait_result != WAIT_OBJECT_0) {
        bn_printLastWindowsError("process_wait");
        CloseHandle(process->handle);
        process->handle = NULL;
        process->running = false;
        return state;
    }

    DWORD exit_code = 0;
    if (!GetExitCodeProcess(process->handle, &exit_code)) {
        bn_printLastWindowsError("process_wait");
    }
    state.exit_code = (i32)exit_code;

    CloseHandle(process->handle);
    process->handle = NULL;
#else
    i32 status = 0;
    pid_t result = waitpid((pid_t)process->pid, &status, 0);
    if (result < 0) {
        bn_logErrorf("process_wait: waitpid failed: %s", strerror(errno));
        process->running = false;
        return state;
    }

    if (WIFEXITED(status)) {
        state.exit_code = WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
        state.signaled = true;
        state.exit_code = WTERMSIG(status);
    }
#endif

    process->running = false;
    state.success = !state.signaled && state.exit_code == 0;
    return state;
}

static bn_array(String) bn__splitCmd(String cmd, BN_Allocator* alloc) {
    bn_array(String) tokens = bn_strSplit(cmd, ' ', alloc);
    isize token_count = bn_arrayLength(tokens);

    bn_array(String) args = NULL;
    bn_arrayInitReserve(args, alloc, (usize)token_count);

    for (isize i = 0; i < token_count; i++) {
        if (tokens[i].length == 0) {
            continue;
        }

        isize quotes = 0;
        isize end = i;
        while (end < token_count) {
            for (isize j = 0; j < tokens[end].length; j++) {
                if (tokens[end].ptr[j] == '"') {
                    quotes++;
                }
            }
            if (quotes % 2 == 0) {
                break;
            }
            end++;
        }

        if (end == i && quotes == 0) {
            bn_arrayAppend(args, tokens[i]);
            continue;
        }

        isize cap = end - i;
        for (isize k = i; k <= end && k < token_count; k++) {
            cap += tokens[k].length;
        }
        char* arg = bn_allocPushArrayNZ(alloc, char, cap + 1);
        assert(arg != NULL);

        isize len = 0;
        for (isize k = i; k <= end && k < token_count; k++) {
            if (k > i) {
                arg[len++] = ' ';
            }
            for (isize j = 0; j < tokens[k].length; j++) {
                if (tokens[k].ptr[j] != '"') {
                    arg[len++] = tokens[k].ptr[j];
                }
            }
        }
        arg[len] = '\0';
        String joined = {arg, len};
        bn_arrayAppend(args, joined);

        i = end;
    }

    return args;
}

void bn_runCmd(String cmd, BN_Allocator* alloc) {
    bn_logInfof("runCmd: %.*s", strFmt(cmd));

    bn_array(String) cmds = bn__splitCmd(cmd, alloc);

    BN_ProcessDesc desc = {0};
    desc.command = cmds;
    desc.command_length = bn_arrayLength(cmds);

    BN_Process process = {0};
    if (!bn_processStart(&desc, &process, alloc)) {
        bn_logErrorf("%.*s: %s", strFmt(cmd), "failed to start");
        return;
    }

    BN_ProcessState state = bn_processWait(&process);
    if (!state.success) {
        bn_logErrorf("%.*s: exited with %d", strFmt(cmd), state.exit_code);
    }
}

#endif

#if defined(__cplusplus)
}
#endif
