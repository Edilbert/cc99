#ifndef _INTTYPES_H
#define _INTTYPES_H
#include <stdint.h>
typedef struct { intmax_t quot, rem; } imaxdiv_t;
#ifndef _WCHAR_T
#define _WCHAR_T
typedef int wchar_t;
#endif
intmax_t  imaxabs(intmax_t j);
imaxdiv_t imaxdiv(intmax_t numer, intmax_t denom);
intmax_t  strtoimax(const char *nptr, char **endptr, int base);
uintmax_t strtoumax(const char *nptr, char **endptr, int base);
intmax_t  wcstoimax(const wchar_t *nptr, wchar_t **endptr, int base);
uintmax_t wcstoumax(const wchar_t *nptr, wchar_t **endptr, int base);
#if !defined(__cplusplus) || defined(__STDC_FORMAT_MACROS)
#define PRId8          "d"
#define PRIdLEAST8     "d"
#define PRIdFAST8      "d"
#define PRId16         "d"
#define PRIdLEAST16    "d"
#define PRIdFAST16     "d"
#define PRId32         "ld"
#define PRIdLEAST32    "ld"
#define PRIdFAST32     "ld"
#ifndef __CC99_SHORT__
#define PRId64         "lld"
#endif
#ifndef __CC99_SHORT__
#define PRIdLEAST64    "lld"
#endif
#ifndef __CC99_SHORT__
#define PRIdFAST64     "lld"
#endif
#ifndef __CC99_SHORT__
#define PRIdMAX        "lld"
#else
#define PRIdMAX        "ld"
#endif
#define PRIdPTR        "d"
#define PRIi8          "i"
#define PRIiLEAST8     "i"
#define PRIiFAST8      "i"
#define PRIi16         "i"
#define PRIiLEAST16    "i"
#define PRIiFAST16     "i"
#define PRIi32         "li"
#define PRIiLEAST32    "li"
#define PRIiFAST32     "li"
#ifndef __CC99_SHORT__
#define PRIi64         "lli"
#endif
#ifndef __CC99_SHORT__
#define PRIiLEAST64    "lli"
#endif
#ifndef __CC99_SHORT__
#define PRIiFAST64     "lli"
#endif
#ifndef __CC99_SHORT__
#define PRIiMAX        "lli"
#else
#define PRIiMAX        "li"
#endif
#define PRIiPTR        "i"
#define PRIo8          "o"
#define PRIoLEAST8     "o"
#define PRIoFAST8      "o"
#define PRIo16         "o"
#define PRIoLEAST16    "o"
#define PRIoFAST16     "o"
#define PRIo32         "lo"
#define PRIoLEAST32    "lo"
#define PRIoFAST32     "lo"
#ifndef __CC99_SHORT__
#define PRIo64         "llo"
#endif
#ifndef __CC99_SHORT__
#define PRIoLEAST64    "llo"
#endif
#ifndef __CC99_SHORT__
#define PRIoFAST64     "llo"
#endif
#ifndef __CC99_SHORT__
#define PRIoMAX        "llo"
#else
#define PRIoMAX        "lo"
#endif
#define PRIoPTR        "o"
#define PRIu8          "u"
#define PRIuLEAST8     "u"
#define PRIuFAST8      "u"
#define PRIu16         "u"
#define PRIuLEAST16    "u"
#define PRIuFAST16     "u"
#define PRIu32         "lu"
#define PRIuLEAST32    "lu"
#define PRIuFAST32     "lu"
#ifndef __CC99_SHORT__
#define PRIu64         "llu"
#endif
#ifndef __CC99_SHORT__
#define PRIuLEAST64    "llu"
#endif
#ifndef __CC99_SHORT__
#define PRIuFAST64     "llu"
#endif
#ifndef __CC99_SHORT__
#define PRIuMAX        "llu"
#else
#define PRIuMAX        "lu"
#endif
#define PRIuPTR        "u"
#define PRIx8          "x"
#define PRIxLEAST8     "x"
#define PRIxFAST8      "x"
#define PRIx16         "x"
#define PRIxLEAST16    "x"
#define PRIxFAST16     "x"
#define PRIx32         "lx"
#define PRIxLEAST32    "lx"
#define PRIxFAST32     "lx"
#ifndef __CC99_SHORT__
#define PRIx64         "llx"
#endif
#ifndef __CC99_SHORT__
#define PRIxLEAST64    "llx"
#endif
#ifndef __CC99_SHORT__
#define PRIxFAST64     "llx"
#endif
#ifndef __CC99_SHORT__
#define PRIxMAX        "llx"
#else
#define PRIxMAX        "lx"
#endif
#define PRIxPTR        "x"
#define PRIX8          "X"
#define PRIXLEAST8     "X"
#define PRIXFAST8      "X"
#define PRIX16         "X"
#define PRIXLEAST16    "X"
#define PRIXFAST16     "X"
#define PRIX32         "lX"
#define PRIXLEAST32    "lX"
#define PRIXFAST32     "lX"
#ifndef __CC99_SHORT__
#define PRIX64         "llX"
#endif
#ifndef __CC99_SHORT__
#define PRIXLEAST64    "llX"
#endif
#ifndef __CC99_SHORT__
#define PRIXFAST64     "llX"
#endif
#ifndef __CC99_SHORT__
#define PRIXMAX        "llX"
#else
#define PRIXMAX        "lX"
#endif
#define PRIXPTR        "X"
#define SCNd8          "hhd"
#define SCNdLEAST8     "hhd"
#define SCNdFAST8      "hhd"
#define SCNd16         "hd"
#define SCNdLEAST16    "hd"
#define SCNdFAST16     "d"
#define SCNd32         "ld"
#define SCNdLEAST32    "ld"
#define SCNdFAST32     "ld"
#ifndef __CC99_SHORT__
#define SCNd64         "lld"
#endif
#ifndef __CC99_SHORT__
#define SCNdLEAST64    "lld"
#endif
#ifndef __CC99_SHORT__
#define SCNdFAST64     "lld"
#endif
#ifndef __CC99_SHORT__
#define SCNdMAX        "lld"
#else
#define SCNdMAX        "ld"
#endif
#define SCNdPTR        "d"
#define SCNi8          "hhi"
#define SCNiLEAST8     "hhi"
#define SCNiFAST8      "hhi"
#define SCNi16         "hi"
#define SCNiLEAST16    "hi"
#define SCNiFAST16     "i"
#define SCNi32         "li"
#define SCNiLEAST32    "li"
#define SCNiFAST32     "li"
#ifndef __CC99_SHORT__
#define SCNi64         "lli"
#endif
#ifndef __CC99_SHORT__
#define SCNiLEAST64    "lli"
#endif
#ifndef __CC99_SHORT__
#define SCNiFAST64     "lli"
#endif
#ifndef __CC99_SHORT__
#define SCNiMAX        "lli"
#else
#define SCNiMAX        "li"
#endif
#define SCNiPTR        "i"
#define SCNo8          "hho"
#define SCNoLEAST8     "hho"
#define SCNoFAST8      "hho"
#define SCNo16         "ho"
#define SCNoLEAST16    "ho"
#define SCNoFAST16     "o"
#define SCNo32         "lo"
#define SCNoLEAST32    "lo"
#define SCNoFAST32     "lo"
#ifndef __CC99_SHORT__
#define SCNo64         "llo"
#endif
#ifndef __CC99_SHORT__
#define SCNoLEAST64    "llo"
#endif
#ifndef __CC99_SHORT__
#define SCNoFAST64     "llo"
#endif
#ifndef __CC99_SHORT__
#define SCNoMAX        "llo"
#else
#define SCNoMAX        "lo"
#endif
#define SCNoPTR        "o"
#define SCNu8          "hhu"
#define SCNuLEAST8     "hhu"
#define SCNuFAST8      "hhu"
#define SCNu16         "hu"
#define SCNuLEAST16    "hu"
#define SCNuFAST16     "u"
#define SCNu32         "lu"
#define SCNuLEAST32    "lu"
#define SCNuFAST32     "lu"
#ifndef __CC99_SHORT__
#define SCNu64         "llu"
#endif
#ifndef __CC99_SHORT__
#define SCNuLEAST64    "llu"
#endif
#ifndef __CC99_SHORT__
#define SCNuFAST64     "llu"
#endif
#ifndef __CC99_SHORT__
#define SCNuMAX        "llu"
#else
#define SCNuMAX        "lu"
#endif
#define SCNuPTR        "u"
#define SCNx8          "hhx"
#define SCNxLEAST8     "hhx"
#define SCNxFAST8      "hhx"
#define SCNx16         "hx"
#define SCNxLEAST16    "hx"
#define SCNxFAST16     "x"
#define SCNx32         "lx"
#define SCNxLEAST32    "lx"
#define SCNxFAST32     "lx"
#ifndef __CC99_SHORT__
#define SCNx64         "llx"
#endif
#ifndef __CC99_SHORT__
#define SCNxLEAST64    "llx"
#endif
#ifndef __CC99_SHORT__
#define SCNxFAST64     "llx"
#endif
#ifndef __CC99_SHORT__
#define SCNxMAX        "llx"
#else
#define SCNxMAX        "lx"
#endif
#define SCNxPTR        "x"
#endif
#endif
