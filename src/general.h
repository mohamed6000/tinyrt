#ifndef TINYRT_INCLUDE_GENERAL_H
#define TINYRT_INCLUDE_GENERAL_H

/*

    Tiny runtime base layer for C/C++ projects.

    This runtime is Win32 layer replacement for C Runtime (libc).

    A C style API that works with C and C++.
    The currently supported C version is C99.

    Currently supported compilers are:
        - MSVC
        - GCC


    X86 doesn't work 100% on MSVC.
    X86 is currently broken on GCC.


    Use:    #define TINYRT_GENERAL_IMPLEMENTATION
    before: #include "general.h"
    to include the implementation code.

    You'll have to compile with -GS- -Gs1000000000 on MSVC or with
    -mno-stack-arg-probe on GCC to disable _chkstk and also specify 
    stack size for the program:
        /stack:0x200000,200000   (MSVC)
        --stack=0x200000,200000  (GCC)
    Or you can re-implement the _chkstk.

*/

#define TINYRT_ENABLE_ASSERTS

/******** Compiler detection ********/

#if defined(__clang__)
    // Clang compiler.
    #define COMPILER_CLANG 1

    // Platform detection for clang.
    #if defined(_WIN32)
        #define OS_WINDOWS 1
    #elif defined(__gnu_linux__)
        #define OS_LINUX 1
    #elif defined(__APPLE__) && defined(__MACH__)
        #define OS_MAC 1
    #else
        #error Missing OS platform
    #endif

    // Architecture detection for clang.
    #if defined(__amd64__)
        #define ARCH_X64 1
    #elif defined(__i386__)
        #define ARCH_X86 1
    #elif defined(__arm__)
        #define ARCH_ARM 1
    #elif defined(__arm64__)
        #define ARCH_ARM64 1
    #else 
        #error Unknown architecture
    #endif

#elif defined(_MSC_VER)
    // Microsoft compiler.
    #define COMPILER_CL 1

    // Platform detection for msvc.
    #if defined(_WIN32)
        #define OS_WINDOWS 1
    #else
        #error Missing OS platform
    #endif

    // Architecture detection for msvc.
    #if defined(_M_AMD64)
        #define ARCH_X64 1
    #elif defined(_M_IX86)
        #define ARCH_X86 1
    #elif defined(_M_ARM)
        #define ARCH_ARM 1
    #else
        #error Unknown architecture
    #endif

#elif defined(__GNUC__)
    // GNU C Compiler.
    #define COMPILER_GCC 1

    // Platform detection for gcc.
    #if defined(_WIN32)
        #define OS_WINDOWS 1
    #elif defined(__gnu_linux__)
        #define OS_LINUX 1
    #elif defined(__APPLE__) && defined(__MACH__)
        #define OS_MAC 1
    #else
        #error Missing OS platform
    #endif

    // Architecture detection for gcc.
    #if defined(__amd64__)
        #define ARCH_X64 1
    #elif defined(__i386__)
        #define ARCH_X86 1
    #elif defined(__arm__)
        #define ARCH_ARM 1
    #elif defined(__aarch64__)
        #define ARCH_ARM64 1
    #else
        #error Unknown architecture
    #endif
#endif


// Language detection.
#ifdef __cplusplus
    #define LANGUAGE_CPP 1
#else
    #define LANGUAGE_C 1
#endif


#if !defined(COMPILER_CL)
    #define COMPILER_CL 0
#endif
#if !defined(COMPILER_CLANG)
    #define COMPILER_CLANG 0
#endif
#if !defined(COMPILER_GCC)
    #define COMPILER_GCC 0
#endif

#if !defined(OS_WINDOWS)
    #define OS_WINDOWS 0
#endif
#if !defined(OS_LINUX)
    #define OS_LINUX 0
#endif
#if !defined(OS_MAC)
    #define OS_MAC 0
#endif

#if !defined(ARCH_X64)
    #define ARCH_X64 0
#endif
#if !defined(ARCH_X86)
    #define ARCH_X86 0
#endif
#if !defined(ARCH_ARM)
    #define ARCH_ARM 0
#endif
#if !defined(ARCH_ARM64)
    #define ARCH_ARM64 0
#endif

#if !defined(LANGUAGE_CPP)
    #define LANGUAGE_CPP 0
#endif
#if !defined(LANGUAGE_C)
    #define LANGUAGE_C 0
#endif


/******** Primitives ********/
#include <stdint.h>
#include <stddef.h>

typedef int8_t   s8;
typedef int16_t  s16;
typedef int32_t  s32;
typedef int64_t  s64;

typedef uint8_t   u8;
typedef uint16_t  u16;
typedef uint32_t  u32;
typedef uint64_t  u64;

typedef float  float32;
typedef double float64;

typedef uintptr_t umm;
typedef intptr_t  smm;

typedef s64 b64;  // For consistency.
typedef s32 b32;
typedef s16 b16;  // For consistency.
typedef s8  b8;   // For consistency.

#if LANGUAGE_CPP
#define null 0
#define TINYRT_EXTERN extern "C"
#else
#define null ((void *)0)
#define TINYRT_EXTERN
#endif

#define size_of sizeof
#define offset_of(Type, member) (umm)&(((Type *)null)->member)
#define array_count(a) (size_of(a) / size_of(a[0]))

#if COMPILER_CL
#define UNUSED(x) (void)(x)
#else
#define UNUSED(x) (void)size_of(x)
#endif

#define CONCAT_INTERNAL(x, y) x##y
#define CONCAT(x, y) CONCAT_INTERNAL(x, y)

#define STRINGIFY2(s) #s
#define STRINGIFY(s) STRINGIFY2(s)

#define Min(a, b) (((a) < (b)) ? (a) : (b))
#define Max(a, b) (((a) > (b)) ? (a) : (b))

#define pointer_to_u32(ptr) (u32)(((u8 *)ptr) - ((u8 *)null))
#define pointer_to_type(Type, ptr) (Type)(((u8 *)ptr) - ((u8 *)null))

#define u32_to_pointer(Type, n) (Type *)(((u8 *)null) + (n))
#define int2_to_pointer(Type, n) (Type *)(((u8 *)null) + (n))

#define M_PI 3.14159265358979323846
#define TAU 6.283185307179586476925

#define absolute_value(x) ((x) < 0 ? (-(x)) : (x))

#define for_range(it, start, end) for (s64 it = start; it <= end; ++it)


#if COMPILER_GCC
    #define debug_break() __builtin_trap()
#elif COMPILER_CL
    #define debug_break() __debugbreak()
#else
    #if ARCH_X64
        #define debug_break() *((int *)null) = 0
    #else
        #error Unknown architecture for debug_break
    #endif
#endif


#ifdef TINYRT_ENABLE_ASSERTS
// https://nullprogram.com/blog/2022/06/26/
#define assert(expression) \
do { \
    if (!(expression)) { \
        write_cstring_error("Assertion Failure: " STRINGIFY(expression) " at " __FILE__ ":" STRINGIFY(__LINE__) "\n"); \
        if (tinyrt_abort_error_message("Assertion Failed", "Assert Failed\n" STRINGIFY(expression) "\nAt: " __FILE__ ":" STRINGIFY(__LINE__) "\n")) { \
            debug_break(); \
        } \
    } \
} while (0)

#else
#define assert(expression)
#endif


#define INVALID_DEFAULT_CASE() default: {assert(!"Invalid Default Case");} break


#if LANGUAGE_C
#include <stdbool.h>

#define static_assert(c) typedef char CONCAT(static_assertion,__LINE__)[(c) ? 1 : -1]
#endif

static_assert(size_of(s8)  == 1);
static_assert(size_of(s16) == 2);
static_assert(size_of(s32) == 4);
static_assert(size_of(s64) == 8);

static_assert(size_of(u8)  == 1);
static_assert(size_of(u16) == 2);
static_assert(size_of(u32) == 4);
static_assert(size_of(u64) == 8);

static_assert(size_of(float32) == 4);
static_assert(size_of(float64) == 8);

static_assert(size_of(umm) == size_of(void *));
static_assert(size_of(smm) == size_of(void *));

static_assert(size_of(b8)  == 1);
static_assert(size_of(b16) == 2);
static_assert(size_of(b32) == 4);
static_assert(size_of(b64) == 8);

/******** Min/Max type size ********/

#define MIN_S8  0x80 // -128
#define MAX_S8  0x7f // 127

#define MIN_S16  0x8000 // -32768
#define MAX_S16  0x7fff // 32767

#define MIN_S32  0x80000000 // -2147483648
#define MAX_S32  0x7fffffff // 2147483647

#define MIN_S64  0x8000000000000000llu // -2^63
#define MAX_S64  0x7fffffffffffffffllu // 2^63 - 1

#define MAX_U8   0xff               // 255
#define MAX_U16  0xffff             // 65535
#define MAX_U32  0xffffffff         // 4294967295
#define MAX_U64  0xffffffffffffffff // 2^64 - 1

#define F32_MIN  1.17549435e-38f
#define F32_MAX  3.40282347e+38f

#define F64_MIN   2.2250738585072014e-308
#define F64_MAX   1.7976931348623157e+308


#define BIT(x) (1 << (x))
#define KB(x) ((x) * 1024llu)
#define MB(x) ((x) * 1024llu * 1024llu)
#define GB(x) ((x) * 1024llu * 1024llu * 1024llu)


typedef enum Operating_System {
    OPERATING_SYSTEM_NONE,
    OPERATING_SYSTEM_WINDOWS,
    OPERATING_SYSTEM_LINUX,
    OPERATING_SYSTEM_MAC,

    OPERATING_SYSTEM_COUNT,
} Operating_System;

typedef enum Architecture {
    ARCHITECTURE_NONE,
    ARCHITECTURE_X64,
    ARCHITECTURE_X86,
    ARCHITECTURE_ARM,
    ARCHITECTURE_ARM64,
    
    ARCHITECTURE_COUNT,
} Architecture;

// Custom Allocators.

typedef enum Allocator_Mode {
    ALLOCATOR_ALLOCATE,
    ALLOCATOR_RESIZE,
    ALLOCATOR_FREE,
    ALLOCATOR_FREE_ALL,
} Allocator_Mode;

#define ALLOCATOR_PROC(name) void *name(Allocator_Mode mode, s64 size, s64 old_size, void *old_memory, void *allocator_data)

typedef ALLOCATOR_PROC(Allocator_Proc);

typedef struct Allocator {
    Allocator_Proc *proc;
    void *data;
} Allocator;

// Heap allocator.
TINYRT_EXTERN void *default_allocator_proc(Allocator_Mode mode, s64 size, s64 old_size, void *old_memory, void *allocator_data);


/******** String ********/

typedef struct String {
    s64 count;
    u8 *data;
} String;

#if LANGUAGE_CPP
#define S(s) String{size_of(s)-1, (u8 *)(s)}
#else
#define S(s) (String){size_of(s)-1, (u8 *)(s)}
#endif

inline String make_string(u8 *data, s64 count) {
    String result;
    result.count = count;
    result.data  = data;
    return result;
}



/******** Custom Loggers ********/

typedef enum Log_Mode {
    LOG_NONE,
    LOG_MINIMAL,
    LOG_EVERYDAY,
    LOG_VERBOSE,
} Log_Mode;

#define LOGGER_PROC(name) void name(String message, String ident, Log_Mode mode, void *data)
typedef LOGGER_PROC(Logger_Proc);

// Cross-platform write string functions.
TINYRT_EXTERN void write_cstring_output(const char *s);
TINYRT_EXTERN void write_cstring_error(const char *s);
TINYRT_EXTERN void write_string_size(const char *s, u32 count, bool to_standard_error);
TINYRT_EXTERN void write_string_output(String s);
TINYRT_EXTERN void write_string_error(String s);

#if LANGUAGE_CPP
void write_string(const char *s, bool to_standard_error = false);
void write_string(const char *s, u32 count, bool to_standard_error = false);

void write_string(String s, bool to_standard_error = false);
#endif

inline void default_logger(String ident, String message, Log_Mode mode, void *data) {
    UNUSED(mode);
    UNUSED(data);

    if (ident.count) {
        write_cstring_output("[");
        write_string_output(ident);
        write_cstring_output("]: ");
    }

    write_string_output(message);
    write_cstring_output("\n");
}

TINYRT_EXTERN bool tinyrt_abort_error_message(const char *title, const char *message);



TINYRT_EXTERN void * __cdecl tinyrt_memchr(void *ptr, int ch, size_t count);
TINYRT_EXTERN int __cdecl tinyrt_memcmp(void *ptr1, void *ptr2, size_t num);
TINYRT_EXTERN void *tinyrt_memmove(void *dest, void *src, size_t count);







/******** Utility functions ********/

inline u16 swap2(u16 mem) {
    u16 a = mem >> 8;
    u16 b = (mem & 0xFF) << 8;
    
    u16 result = a | b;
    return result;
}

inline u32 swap4(u32 mem) {
    u32 a = (mem >> 24);
    u32 b = (mem >> 16) & 0xFF;
    u32 c = (mem >>  8) & 0xFF;
    u32 d = (mem) & 0xFF;
    
    u32 result = (d << 24) | (c << 16) | (b << 8) | a;
    return result;
}

inline u32 find_least_significant_set_bit(u32 value) {
#if COMPILER_CL
    unsigned long result = 0;
    _BitScanForward(&result, value);
    return result;
#elif COMPILER_GCC
    return __builtin_ctz(value);
#else
    for (u32 test = 0; test < 32; ++test) {
        if (value & (1 << test)) {
            return test;
        }
    }

    return 0;
#endif
}

#if LANGUAGE_CPP
inline void Clamp(int *pointer, int low, int high) {
    if (*pointer < low) { *pointer = low; }
    if (*pointer > high) { *pointer = high; }
}

inline void Clamp(float *pointer, float low, float high) {
    if (*pointer < low) { *pointer = low; }
    if (*pointer > high) { *pointer = high; }
}
#else
#define Clamp(v, l, h) (((v) < (l)) ? (l) : (((v) > (h)) ? (h) : (v)))
#endif

inline Operating_System operating_system_get_current(void) {
    Operating_System result = OPERATING_SYSTEM_NONE;
#if OS_WINDOWS
    result = OPERATING_SYSTEM_WINDOWS;
#elif OS_LINUX
    result = OPERATING_SYSTEM_LINUX;
#elif OS_MAC
    result = OPERATING_SYSTEM_MAC;
#endif

    return result;
}

inline Architecture architecture_get_current(void) {
    Architecture result = ARCHITECTURE_NONE;
#if ARCH_X64
    result = ARCHITECTURE_X64;
#elif ARCH_X86
    result = ARCHITECTURE_X86;
#elif ARCH_ARM
    result = ARCHITECTURE_ARM;
#elif ARCH_ARM64
    result = ARCHITECTURE_ARM64;
#endif

    return result;
}

inline const char *operating_system_to_string(Operating_System os) {
    const char *result = null;
    switch (os) {
        case OPERATING_SYSTEM_WINDOWS:
            result = "Windows";
            break;

        case OPERATING_SYSTEM_LINUX:
            result = "Linux";
            break;

        case OPERATING_SYSTEM_MAC:
            result = "Mac";
            break;

        default: break;
    }

    return result;
}

inline const char *architecture_to_string(Architecture arch) {
    const char *result = null;
    switch (arch) {
        case ARCHITECTURE_X64:
            result = "X64";
            break;

        case ARCHITECTURE_X86:
            result = "X86";
            break;

        case ARCHITECTURE_ARM:
            result = "ARM";
            break;

        case ARCHITECTURE_ARM64:
            result = "ARM64";
            break;

        default: break;
    }

    return result;
}

inline void my_panic(void) {
    write_string_error(S("Panic.\n"));
    debug_break();
}

// Ratio helpers.

inline float safe_ratio_0(float n, float d) {
    float result = 0;

    if (d != 0) {
        result = n/d;
    }

    return result;
}

inline float safe_ratio_1(float n, float d) {
    float result = 1;

    if (d != 0) {
        result = n/d;
    }

    return result;
}

inline float safe_ratio_n(float a, float b, float n) {
    float result = n;

    if (b != 0) {
        result = a/b;
    }

    return result;
}

// String helpers.

inline bool strings_are_equal(String a, String b) {
    if (a.count != b.count) return false;

    for (s64 index = 0; index < a.count; ++index) {
        if (a.data[index] != b.data[index]) {
            return false;
        }
    }

    return true;
}

#if LANGUAGE_CPP
inline bool strings_are_equal(char *a, char *b) {
#else
inline bool cstrings_are_equal(char *a, char *b) {
#endif
    bool result = (a == b);

    if (a && b) {
        while (*a && *b && (*a == *b)) {
            ++a;
            ++b;
        }

        result = ((*a == 0) && (*b == 0));
    }

    return result;
}

#if LANGUAGE_CPP
inline bool strings_are_equal(s64 length_a, char *a, s64 length_b, char *b) {
#else
inline bool strings_are_equal_size(s64 length_a, char *a, s64 length_b, char *b) {
#endif
    bool result = (length_a == length_b);

    if (result) {
        result = true;
        for (s64 index = 0; index < length_a; ++index) {
            if (a[index] != b[index]) {
                result = false;
                break;
            }
        }
    }

    return result;
}

#if LANGUAGE_CPP
inline bool strings_are_equal(s64 length_a, char *a, char *b) {
#else
inline bool strings_are_equal_first_size(s64 length_a, char *a, char *b) {
#endif
    char *it = b;
    for (s64 index = 0; index < length_a; ++index, ++it) {
        if ((*it == 0) || (a[index] != *it)) {
            return false;
        }
    }

    bool result = (*it == 0);
    return result;
}

inline bool is_end_of_line(int c) {
    bool result = ((c == '\n') || (c == '\r'));
    return result;
}

inline bool is_white_space(int c) {
    bool result = ((c == ' ') || 
                   (c == '\t') ||
                   (c == '\v') || 
                   (c == '\f') || 
                   (c == '\n') ||
                   (c == '\r'));

    return result;
}

inline bool is_digit(int c) {
    bool result = (c >= '0') && (c <= '9');
    return result;
}

inline s64 string_length(const char *s) {
    if (!s) return 0;

    const char *it = s;
    while (*it++);

    return (s64)(it-1 - s);
}

inline char *eat_spaces(char *s) {
    char *it = s;
    while (*it == ' ') {
        it++;
    }

    return it;
}

inline char *get_extension(char *s) {
    char *result = null;

    char *it = s;
    while (*it) {
        if (*it == '.') result = it;

        it++;
    }

    return result;
}

inline char *find_character_from_right(char *s, u8 c) {
    s64 length = string_length(s);

    for (s64 i = length - 1; i >= 0; --i) {
        if (s[i] == c) {
            return s + i;
        }
    }

    return null;
}

inline char *path_cleanup(char *s) {
    char *it = s;
    while (*it) {
        if (*it == '\\') *it = '/';

        it++;
    }

    return s;
}

inline void advance(String *s, s64 amount) {
    s->data  += amount;
    s->count -= amount;
}



/******** Platform specific helper functions ********/
TINYRT_EXTERN void exit(s32 status);



#endif  // TINYRT_INCLUDE_GENERAL_H













/******** TinyRT Implementation ********/

#ifdef TINYRT_GENERAL_IMPLEMENTATION

#if OS_WINDOWS

#ifdef TINYRT_INCLUDE_WINDEFS
#include "windefs.h"
#else
#define WIN32_LEAN_AND_MEAN
#define WIN32_MEAN_AND_LEAN
#include <windows.h>
#endif


#if COMPILER_CL
TINYRT_EXTERN int _fltused = 0x9875;


// memset, memcpy, will get replaced with intrinsics.

void * __cdecl memcpy(void *dest, const void *src, size_t count);
#pragma intrinsic(memcpy)

void * __cdecl memset(void *_Dst, int _Val, size_t _Size);
#pragma intrinsic(memset)

#elif COMPILER_GCC
void * __cdecl memcpy(void *dest, const void *src, size_t count);

void * __cdecl memset(void *_Dst, int _Val, size_t _Size);
#endif


static HANDLE windows_standard_output;
static HANDLE windows_standard_error;


TINYRT_EXTERN void write_cstring_output(const char *s) {
    DWORD written = 0;
    s32 status = WriteFile(windows_standard_output, s, string_length(s), &written, null);
    UNUSED(status);
}

TINYRT_EXTERN void write_cstring_error(const char *s) {
    DWORD written = 0;
    s32 status = WriteFile(windows_standard_error, s, string_length(s), &written, null);
    UNUSED(status);
}

TINYRT_EXTERN void write_string_size(const char *s, u32 count, bool to_standard_error) {
    DWORD written = 0;
    HANDLE handle = to_standard_error ? windows_standard_error : windows_standard_output;
    s32 status = WriteFile(handle, s, count, &written, null);
    UNUSED(status);
}

TINYRT_EXTERN void write_string_output(String s) {
    DWORD written = 0;
    s32 status = WriteFile(windows_standard_output, s.data, s.count, &written, null);
    UNUSED(status);
}

TINYRT_EXTERN void write_string_error(String s) {
    DWORD written = 0;
    s32 status = WriteFile(windows_standard_error, s.data, s.count, &written, null);
    UNUSED(status);
}

#if LANGUAGE_CPP
void write_string(const char *s, bool to_standard_error) {
    DWORD written = 0;
    HANDLE handle = to_standard_error ? windows_standard_error : windows_standard_output;
    s32 status = WriteFile(handle, s, string_length(s), &written, null);
    UNUSED(status);
}

void write_string(const char *s, u32 count, bool to_standard_error) {
    DWORD written = 0;
    HANDLE handle = to_standard_error ? windows_standard_error : windows_standard_output;
    s32 status = WriteFile(handle, s, count, &written, null);
    UNUSED(status);
}

void write_string(String s, bool to_standard_error) {
    DWORD written = 0;
    HANDLE handle = to_standard_error ? windows_standard_error : windows_standard_output;
    s32 status = WriteFile(handle, s.data, s.count, &written, null);
    UNUSED(status);
}
#endif

TINYRT_EXTERN bool tinyrt_abort_error_message(const char *title, const char *message) {
    int id = MessageBoxA(null, message, title, MB_ABORTRETRYIGNORE | MB_ICONERROR | MB_SYSTEMMODAL | MB_DEFBUTTON3);
    if (id == IDABORT) {
        ExitProcess(3);
    }

    return (id == IDRETRY);
}



TINYRT_EXTERN void exit(s32 status) {
    ExitProcess(status);
}



// Console Entry Point.
#define CMDLINE_CMD_MAX  32767  // max command line length on Windows
#define CMDLINE_ARGV_MAX (16384+(98298+(int)sizeof(char*))/(int)sizeof(char*))

// CommandLineToArgvW requires linking with the shellapi.
// https://nullprogram.com/blog/2022/02/18/
TINYRT_EXTERN s32 cmdline_to_argv8(const u16 *cmd, char **argv) {
    int argc  = 1;  // worst case: argv[0] is an empty string
    int state = 6;  // special argv[0] state
    int slash = 0;
    char *buf = (char *)(argv + 16384);  // second half: byte buffer

    argv[0] = buf;
    while (*cmd) {
        int c = *cmd++;
        if (c>>10 == 0x36 && *cmd>>10 == 0x37) {  // surrogates?
            c = 0x10000 + ((c - 0xd800)<<10) + (*cmd++ - 0xdc00);
        }

        switch (state) {
        case 0: switch (c) {  // outside token
                case 0x09:
                case 0x20: continue;
                case 0x22: argv[argc++] = buf;
                           state = 2;
                           continue;
                case 0x5c: argv[argc++] = buf;
                           slash = 1;
                           state = 3;
                           break;
                default  : argv[argc++] = buf;
                           state = 1;
                } break;
        case 1: switch (c) {  // inside unquoted token
                case 0x09:
                case 0x20: *buf++ = 0;
                           state = 0;
                           continue;
                case 0x22: state = 2;
                           continue;
                case 0x5c: slash = 1;
                           state = 3;
                           break;
                } break;
        case 2: switch (c) {  // inside quoted token
                case 0x22: state = 5;
                           continue;
                case 0x5c: slash = 1;
                           state = 4;
                           break;
                } break;
        case 3:
        case 4: switch (c) {  // backslash sequence
                case 0x22: buf -= (1 + slash) >> 1;
                           if (slash & 1) {
                               state -= 2;
                               break;
                           } // fallthrough
                default  : cmd -= 1 + (c >= 0x10000);
                           state -= 2;
                           continue;
                case 0x5c: slash++;
                } break;
        case 5: switch (c) {  // quoted token exit
                default  : cmd -= 1 + (c >= 0x10000);
                           state = 1;
                           continue;
                case 0x22: state = 1;
                } break;
        case 6: switch (c) {  // begin argv[0]
                case 0x09:
                case 0x20: *buf++ = 0;
                           state = 0;
                           continue;
                case 0x22: state = 8;
                           continue;
                default  : state = 7;
                } break;
        case 7: switch (c) {  // unquoted argv[0]
                case 0x09:
                case 0x20: *buf++ = 0;
                           state = 0;
                           continue;
                } break;
        case 8: switch (c) {  // quoted argv[0]
                case 0x22: *buf++ = 0;
                           state = 0;
                           continue;
                } break;
        }

        // WTF-8/UTF-8 encoding
        switch ((c >= 0x80) + (c >= 0x800) + (c >= 0x10000)) {
        case 0: *buf++ = 0x00 | ((c >>  0)     ); break;
        case 1: *buf++ = 0xc0 | ((c >>  6)     );
                *buf++ = 0x80 | ((c >>  0) & 63); break;
        case 2: *buf++ = 0xe0 | ((c >> 12)     );
                *buf++ = 0x80 | ((c >>  6) & 63);
                *buf++ = 0x80 | ((c >>  0) & 63); break;
        case 3: *buf++ = 0xf0 | ((c >> 18)     );
                *buf++ = 0x80 | ((c >> 12) & 63);
                *buf++ = 0x80 | ((c >>  6) & 63);
                *buf++ = 0x80 | ((c >>  0) & 63); break;
        }
    }

    *buf = 0;
    argv[argc] = 0;
    return argc;
}

#if COMPILER_GCC
TINYRT_EXTERN __attribute((weak)) void __main(void) { }

// __attribute((externally_visible))  // for -fwhole-program
#endif
TINYRT_EXTERN void __stdcall mainCRTStartup(void) {
    int main(int argc, char **argv);

    windows_standard_output = GetStdHandle(STD_OUTPUT_HANDLE);
    windows_standard_error  = GetStdHandle(STD_ERROR_HANDLE);

    static char *argv[CMDLINE_ARGV_MAX];
    
    s32 argc = cmdline_to_argv8((u16 *)GetCommandLineW(), argv);

    int retval = main(argc, argv);
    ExitProcess(retval);
}


// GUI Entry Point.
TINYRT_EXTERN void __stdcall WinMainCRTStartup(void) {
    int main(int argc, char **argv);

    int retval = main(0, null);
    ExitProcess(retval);
}


TINYRT_EXTERN void *default_allocator_proc(Allocator_Mode mode, s64 size, s64 old_size, void *old_memory, void *allocator_data) {
    UNUSED(allocator_data);

    switch (mode) {
        case ALLOCATOR_ALLOCATE:
            return HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, size);

        case ALLOCATOR_RESIZE: {
            // Allocate, copy, free.

            void *result = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, size);
            if (result == null) return null;

            if (old_memory && (old_size > 0)) {
                memcpy(result, old_memory, old_size);
                HeapFree(GetProcessHeap(), 0, old_memory);
            }

            return result;
        } break;

        case ALLOCATOR_FREE: {
            HeapFree(GetProcessHeap(), 0, old_memory);
            return null;
        } break;

        case ALLOCATOR_FREE_ALL: {
            // Not supported.
            assert(!"Not supported");
            return null;
        } break;

        default: {
            assert(false);
            return null;
        } break;
    }
}

#endif  // OS_WINDOWS



// Memory and Math helpers.

#if COMPILER_CL
#pragma function(memset)
TINYRT_EXTERN void * __cdecl memset(void *_Dst, int _Val, size_t _Size) {
    unsigned char val = *(unsigned char *)&_Val;
    unsigned char *at = (unsigned char *)_Dst;

    while(_Size--) {
        *at++ = val;
    }

    return _Dst;
}

#pragma function(memcpy)
TINYRT_EXTERN void * __cdecl memcpy(void *dest, const void *src, size_t count) {
    unsigned char *dest8 = (unsigned char *)dest;
    const unsigned char *src8 = (const unsigned char *)src;
    
    while (count--) {
        *dest8++ = *src8++;
    }

    return dest;
}

#if ARCH_X86
// https://hero.handmade.network/forums/code-discussion/t/94-guide_-_how_to_avoid_c_c++_runtime_on_windows

// https://gist.github.com/mmozeiko/6a365d6c483fc721b63a#file-win32_crt_math-cpp

// Following functions are needed only for 32-bit architecture.

#define CRT_LOWORD(x) dword ptr [x+0]
#define CRT_HIWORD(x) dword ptr [x+4]

TINYRT_EXTERN __declspec(naked) void _allmul()
{
    #define A       esp + 8       // stack address of a
    #define B       esp + 16      // stack address of b

    __asm
    {
    push    ebx

    mov     eax,CRT_HIWORD(A)
    mov     ecx,CRT_LOWORD(B)
    mul     ecx             ;eax has AHI, ecx has BLO, so AHI * BLO
    mov     ebx,eax         ;save result

    mov     eax,CRT_LOWORD(A)
    mul     CRT_HIWORD(B)       ;ALO * BHI
    add     ebx,eax         ;ebx = ((ALO * BHI) + (AHI * BLO))

    mov     eax,CRT_LOWORD(A)   ;ecx = BLO
    mul     ecx             ;so edx:eax = ALO*BLO
    add     edx,ebx         ;now edx has all the LO*HI stuff

    pop     ebx

    ret     16              ; callee restores the stack
    }

    #undef A
    #undef B
}

#endif

#elif COMPILER_GCC
TINYRT_EXTERN void *memset(void *_Dst, int _Val, size_t _Size) {
    void *result = _Dst;

    asm volatile (
        "rep stosb"
        : "+D"(_Dst), "+c"(_Size)
        : "a"(_Val)
        : "memory"
    );

    return result;
}

TINYRT_EXTERN void *memcpy(void *dest, const void *src, size_t count) {
    void *result = dest;

    asm volatile (
        "rep movsb"
        : "+D"(dest), "+S"(src), "+c"(count)
        :
        : "memory"
    );

    return result;
}
#endif

TINYRT_EXTERN void * __cdecl tinyrt_memchr(void *ptr, int ch, size_t count) {
    u8 *it = (u8 *)ptr;

    while (count--) {
        if (*it == ch) return it;
        it += 1;
    }

    return null;
}

TINYRT_EXTERN int __cdecl tinyrt_memcmp(void *ptr1, void *ptr2, size_t num) {
    u8 *a = (u8 *)ptr1;
    u8 *b = (u8 *)ptr2;

    while (num--) {
        if (*a > *b) {
            return 1;
        } else if (*a < *b) {
            return -1;
        }

        a++;
        b++;
    }

    return 0;
}

TINYRT_EXTERN void *tinyrt_memmove(void *dest, void *src, size_t count) {
    u8 *cdest = (u8 *)dest;
    u8 *csrc  = (u8 *)src;

    if (dest <= src) {
        while (count--) {
            *cdest++ = *csrc++;
        }
    } else {
        cdest += count - 1;
        csrc += count - 1;

        while (count--) {
            *cdest-- = *csrc--;
        }
    }

    return dest;
}


#endif  // TINYRT_GENERAL_IMPLEMENTATION
