#ifndef _STDINT_H
#define _STDINT_H
/* exact-width integer types (int is 16 bit, long 32 bit, long long 64 bit;
   with cc99 --short long long is 32 bit and there are no 64 bit types) */
typedef signed char        int8_t;
typedef short              int16_t;
typedef long               int32_t;
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned long      uint32_t;
typedef signed char        int_least8_t;
typedef short              int_least16_t;
typedef long               int_least32_t;
typedef unsigned char      uint_least8_t;
typedef unsigned short     uint_least16_t;
typedef unsigned long      uint_least32_t;
typedef signed char        int_fast8_t;
typedef int                int_fast16_t;
typedef long               int_fast32_t;
typedef unsigned char      uint_fast8_t;
typedef unsigned int       uint_fast16_t;
typedef unsigned long      uint_fast32_t;
#ifndef __CC99_SHORT__
typedef long long          int64_t;
typedef unsigned long long uint64_t;
typedef long long          int_least64_t;
typedef unsigned long long uint_least64_t;
typedef long long          int_fast64_t;
typedef unsigned long long uint_fast64_t;
#endif
typedef int                intptr_t;
typedef unsigned int       uintptr_t;
typedef long long          intmax_t;
typedef unsigned long long uintmax_t;

#if !defined(__cplusplus) || defined(__STDC_LIMIT_MACROS)
#define INT8_MIN    (-128)
#define INT8_MAX    127
#define UINT8_MAX   255
#define INT16_MIN   (-32767-1)
#define INT16_MAX   32767
#define UINT16_MAX  65535U
#define INT32_MIN   (-2147483647L-1)
#define INT32_MAX   2147483647L
#define UINT32_MAX  4294967295UL
#ifndef __CC99_SHORT__
#define INT64_MIN   (-9223372036854775807LL-1)
#define INT64_MAX   9223372036854775807LL
#define UINT64_MAX  18446744073709551615ULL
#define INT_LEAST64_MIN  INT64_MIN
#define INT_LEAST64_MAX  INT64_MAX
#define UINT_LEAST64_MAX UINT64_MAX
#define INT_FAST64_MIN   INT64_MIN
#define INT_FAST64_MAX   INT64_MAX
#define UINT_FAST64_MAX  UINT64_MAX
#define INTMAX_MIN   INT64_MIN
#define INTMAX_MAX   INT64_MAX
#define UINTMAX_MAX  UINT64_MAX
#else
#define INTMAX_MIN   INT32_MIN
#define INTMAX_MAX   INT32_MAX
#define UINTMAX_MAX  UINT32_MAX
#endif
#define INT_LEAST8_MIN   INT8_MIN
#define INT_LEAST8_MAX   INT8_MAX
#define UINT_LEAST8_MAX  UINT8_MAX
#define INT_LEAST16_MIN  INT16_MIN
#define INT_LEAST16_MAX  INT16_MAX
#define UINT_LEAST16_MAX UINT16_MAX
#define INT_LEAST32_MIN  INT32_MIN
#define INT_LEAST32_MAX  INT32_MAX
#define UINT_LEAST32_MAX UINT32_MAX
#define INT_FAST8_MIN    INT8_MIN
#define INT_FAST8_MAX    INT8_MAX
#define UINT_FAST8_MAX   UINT8_MAX
#define INT_FAST16_MIN   INT16_MIN
#define INT_FAST16_MAX   INT16_MAX
#define UINT_FAST16_MAX  UINT16_MAX
#define INT_FAST32_MIN   INT32_MIN
#define INT_FAST32_MAX   INT32_MAX
#define UINT_FAST32_MAX  UINT32_MAX
#define INTPTR_MIN   INT16_MIN
#define INTPTR_MAX   INT16_MAX
#define UINTPTR_MAX  UINT16_MAX
#define PTRDIFF_MIN  INT16_MIN
#define PTRDIFF_MAX  INT16_MAX
#define SIG_ATOMIC_MIN INT16_MIN
#define SIG_ATOMIC_MAX INT16_MAX
#define SIZE_MAX     UINT16_MAX
#define WCHAR_MIN    INT16_MIN
#define WCHAR_MAX    INT16_MAX
#define WINT_MIN     INT16_MIN
#define WINT_MAX     INT16_MAX
#endif

#if !defined(__cplusplus) || defined(__STDC_CONSTANT_MACROS)
#define INT8_C(c)    c
#define INT16_C(c)   c
#define INT32_C(c)   c ## L
#define UINT8_C(c)   c
#define UINT16_C(c)  c ## U
#define UINT32_C(c)  c ## UL
#ifndef __CC99_SHORT__
#define INT64_C(c)   c ## LL
#define UINT64_C(c)  c ## ULL
#endif
#ifndef __CC99_SHORT__
#define INTMAX_C(c)  c ## LL
#define UINTMAX_C(c) c ## ULL
#else
#define INTMAX_C(c)  c ## L
#define UINTMAX_C(c) c ## UL
#endif
#endif
#endif
