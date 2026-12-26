#pragma once
#include <stddef.h>
#include <stdint.h>

#if !defined(PLATFORM_64BITS) && (defined(_WIN64) || defined(__x86_64__) || defined(__aarch64__))
#define PLATFORM_64BITS
#endif

typedef unsigned char byte;
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef int32_t int32;
typedef int64_t int64;
typedef uint32_t uint32;
typedef uint64_t uint64;
typedef intptr_t intp;

#define abstract_class class
#ifndef FORCEINLINE
#ifdef _MSC_VER
#define FORCEINLINE __forceinline
#else
#define FORCEINLINE inline __attribute__((always_inline))
#endif
#endif

#ifndef OVERRIDE
#define OVERRIDE override
#endif

typedef unsigned int uint;

#ifndef PRINTF_FORMAT_STRING
#define PRINTF_FORMAT_STRING
#endif

#include <stdint.h>
typedef uintptr_t uintp;
