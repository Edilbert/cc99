/*
 * <wchar.h> and <wctype.h>: "C" locale, one byte per multibyte character
 */
#include <wchar.h>
#include <wctype.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>

/* ---------------- character classes ---------------- */

static int bytev(wint_t c) { return c >= 0 && c < 256; }

int iswalnum(wint_t c) { return bytev(c) && isalnum(c); }
int iswalpha(wint_t c) { return bytev(c) && isalpha(c); }
int iswblank(wint_t c) { return bytev(c) && isblank(c); }
int iswcntrl(wint_t c) { return bytev(c) && iscntrl(c); }
int iswdigit(wint_t c) { return bytev(c) && isdigit(c); }
int iswgraph(wint_t c) { return bytev(c) && isgraph(c); }
int iswlower(wint_t c) { return bytev(c) && islower(c); }
int iswprint(wint_t c) { return bytev(c) && isprint(c); }
int iswpunct(wint_t c) { return bytev(c) && ispunct(c); }
int iswspace(wint_t c) { return bytev(c) && isspace(c); }
int iswupper(wint_t c) { return bytev(c) && isupper(c); }
int iswxdigit(wint_t c) { return bytev(c) && isxdigit(c); }
wint_t towlower(wint_t c) { return bytev(c) ? tolower(c) : c; }
wint_t towupper(wint_t c) { return bytev(c) ? toupper(c) : c; }

static const char *const class_names[] = {
   "alnum", "alpha", "blank", "cntrl", "digit", "graph",
   "lower", "print", "punct", "space", "upper", "xdigit"
};

wctype_t wctype(const char *p)
{
   int i;
   for (i = 0; i < 12; i++) if (!strcmp(p, class_names[i])) return i + 1;
   return 0;
}

int iswctype(wint_t c, wctype_t d)
{
   switch (d)
   {
      case 1: return iswalnum(c);
      case 2: return iswalpha(c);
      case 3: return iswblank(c);
      case 4: return iswcntrl(c);
      case 5: return iswdigit(c);
      case 6: return iswgraph(c);
      case 7: return iswlower(c);
      case 8: return iswprint(c);
      case 9: return iswpunct(c);
      case 10: return iswspace(c);
      case 11: return iswupper(c);
      case 12: return iswxdigit(c);
   }
   return 0;
}

wctrans_t wctrans(const char *p)
{
   if (!strcmp(p, "tolower")) return 1;
   if (!strcmp(p, "toupper")) return 2;
   return 0;
}

wint_t towctrans(wint_t c, wctrans_t d)
{
   if (d == 1) return towlower(c);
   if (d == 2) return towupper(c);
   return c;
}

/* ---------------- strings ---------------- */

size_t wcslen(const wchar_t *s) { const wchar_t *p = s; while (*p) p++; return (size_t)(p - s); }

wchar_t *wcscpy(wchar_t *d, const wchar_t *s) { wchar_t *r = d; while ((*d++ = *s++) != 0) ; return r; }

wchar_t *wcsncpy(wchar_t *d, const wchar_t *s, size_t n)
{
   wchar_t *r = d;
   while (n && *s) { *d++ = *s++; n--; }
   while (n--) *d++ = 0;
   return r;
}

wchar_t *wcscat(wchar_t *d, const wchar_t *s) { wcscpy(d + wcslen(d), s); return d; }

wchar_t *wcsncat(wchar_t *d, const wchar_t *s, size_t n)
{
   wchar_t *p = d + wcslen(d);
   while (n-- && *s) *p++ = *s++;
   *p = 0;
   return d;
}

int wcscmp(const wchar_t *a, const wchar_t *b)
{
   while (*a && *a == *b) { a++; b++; }
   return *a < *b ? -1 : *a > *b;
}

int wcsncmp(const wchar_t *a, const wchar_t *b, size_t n)
{
   for (; n; n--, a++, b++)
   {
      if (*a != *b) return *a < *b ? -1 : 1;
      if (!*a) break;
   }
   return 0;
}

int wcscoll(const wchar_t *a, const wchar_t *b) { return wcscmp(a, b); }

size_t wcsxfrm(wchar_t *d, const wchar_t *s, size_t n)
{
   size_t len = wcslen(s);
   if (len < n) wcscpy(d, s);
   return len;
}

wchar_t *wcschr(const wchar_t *s, wchar_t c)
{
   for (;; s++)
   {
      if (*s == c) return (wchar_t *)s;
      if (!*s) return NULL;
   }
}

wchar_t *wcsrchr(const wchar_t *s, wchar_t c)
{
   const wchar_t *r = NULL;
   for (;; s++)
   {
      if (*s == c) r = s;
      if (!*s) return (wchar_t *)r;
   }
}

size_t wcsspn(const wchar_t *s, const wchar_t *set)
{
   size_t n = 0;
   while (s[n] && wcschr(set, s[n])) n++;
   return n;
}

size_t wcscspn(const wchar_t *s, const wchar_t *set)
{
   size_t n = 0;
   while (s[n] && !wcschr(set, s[n])) n++;
   return n;
}

wchar_t *wcspbrk(const wchar_t *s, const wchar_t *set)
{
   s += wcscspn(s, set);
   return *s ? (wchar_t *)s : NULL;
}

wchar_t *wcsstr(const wchar_t *s, const wchar_t *f)
{
   size_t n = wcslen(f);
   if (!n) return (wchar_t *)s;
   for (; *s; s++) if (*s == *f && !wcsncmp(s, f, n)) return (wchar_t *)s;
   return NULL;
}

wchar_t *wcstok(wchar_t *s, const wchar_t *delim, wchar_t **ptr)
{
   wchar_t *e;
   if (!s) s = *ptr;
   s += wcsspn(s, delim);
   if (!*s) { *ptr = s; return NULL; }
   e = s + wcscspn(s, delim);
   if (*e) *e++ = 0;
   *ptr = e;
   return s;
}

wchar_t *wmemchr(const wchar_t *s, wchar_t c, size_t n)
{
   for (; n; n--, s++) if (*s == c) return (wchar_t *)s;
   return NULL;
}

int wmemcmp(const wchar_t *a, const wchar_t *b, size_t n)
{
   for (; n; n--, a++, b++) if (*a != *b) return *a < *b ? -1 : 1;
   return 0;
}

wchar_t *wmemcpy(wchar_t *d, const wchar_t *s, size_t n) { return memcpy(d, s, n * sizeof(wchar_t)); }
wchar_t *wmemmove(wchar_t *d, const wchar_t *s, size_t n) { return memmove(d, s, n * sizeof(wchar_t)); }

wchar_t *wmemset(wchar_t *s, wchar_t c, size_t n)
{
   wchar_t *p = s;
   while (n--) *p++ = c;
   return s;
}

/* ---------------- conversion ---------------- */

wint_t btowc(int c) { return c == EOF ? WEOF : (unsigned char)c; }
int wctob(wint_t c) { return bytev(c) ? c : EOF; }
int mbsinit(const mbstate_t *ps) { (void)ps; return 1; }

size_t mbrtowc(wchar_t *pwc, const char *s, size_t n, mbstate_t *ps)
{
   (void)ps;
   if (!s) return 0;
   if (!n) return (size_t)-2;
   if (pwc) *pwc = (unsigned char)*s;
   return *s ? 1 : 0;
}

size_t mbrlen(const char *s, size_t n, mbstate_t *ps) { return mbrtowc(NULL, s, n, ps); }

size_t wcrtomb(char *s, wchar_t wc, mbstate_t *ps)
{
   (void)ps;
   if (!s) return 1;
   if (!bytev(wc)) { errno = EILSEQ; return (size_t)-1; }
   *s = (char)wc;
   return 1;
}

size_t mbsrtowcs(wchar_t *dst, const char **src, size_t len, mbstate_t *ps)
{
   const char *s = *src;
   size_t n = 0;
   (void)ps;
   while (!dst || n < len)
   {
      if (dst) dst[n] = (unsigned char)*s;
      if (!*s) { if (dst) *src = NULL; return n; }
      s++;
      n++;
   }
   *src = s;
   return n;
}

size_t wcsrtombs(char *dst, const wchar_t **src, size_t len, mbstate_t *ps)
{
   const wchar_t *s = *src;
   size_t n = 0;
   (void)ps;
   while (!dst || n < len)
   {
      if (!bytev(*s)) { errno = EILSEQ; return (size_t)-1; }
      if (dst) dst[n] = (char)*s;
      if (!*s) { if (dst) *src = NULL; return n; }
      s++;
      n++;
   }
   *src = s;
   return n;
}

/* narrow copy of a wide string (malloc), NULL if out of memory */
static char *narrow(const wchar_t *w)
{
   size_t n = wcslen(w), i;
   char *s = malloc(n + 1);
   if (!s) return NULL;
   for (i = 0; i <= n; i++) s[i] = (char)w[i];
   return s;
}

#define WCSTO(name, type, conv) \
type name(const wchar_t *nptr, wchar_t **endptr, int base) \
{ \
   char *s = narrow(nptr), *e; \
   type v; \
   if (!s) { if (endptr) *endptr = (wchar_t *)nptr; return 0; } \
   v = conv(s, &e, base); \
   if (endptr) *endptr = (wchar_t *)nptr + (e - s); \
   free(s); \
   return v; \
}
WCSTO(wcstol, long, strtol)
WCSTO(wcstoul, unsigned long, strtoul)
WCSTO(wcstoll, long long, strtoll)
WCSTO(wcstoull, unsigned long long, strtoull)

double wcstod(const wchar_t *nptr, wchar_t **endptr)
{
   char *s = narrow(nptr), *e;
   double v;
   if (!s) { if (endptr) *endptr = (wchar_t *)nptr; return 0; }
   v = strtod(s, &e);
   if (endptr) *endptr = (wchar_t *)nptr + (e - s);
   free(s);
   return v;
}

float wcstof(const wchar_t *nptr, wchar_t **endptr) { return (float)wcstod(nptr, endptr); }
long double wcstold(const wchar_t *nptr, wchar_t **endptr) { return wcstod(nptr, endptr); }

size_t wcsftime(wchar_t *s, size_t maxsize, const wchar_t *format, const struct tm *tm)
{
   char *f = narrow(format), *buf;
   size_t n, i;
   if (!f) return 0;
   buf = malloc(maxsize ? maxsize : 1);
   if (!buf) { free(f); return 0; }
   n = strftime(buf, maxsize, f, tm);
   if (n) for (i = 0; i <= n; i++) s[i] = (unsigned char)buf[i];
   free(buf);
   free(f);
   return n;
}

/* ---------------- input / output ---------------- */

wint_t fgetwc(FILE *f) { int c = fgetc(f); return c == EOF ? WEOF : c; }
wint_t getwc(FILE *f) { return fgetwc(f); }
wint_t getwchar(void) { return fgetwc(stdin); }
wint_t ungetwc(wint_t c, FILE *f) { return ungetc(c == WEOF ? EOF : c, f) == EOF ? WEOF : c; }

wint_t fputwc(wchar_t c, FILE *f)
{
   if (!bytev(c)) { errno = EILSEQ; return WEOF; }
   return fputc(c, f) == EOF ? WEOF : c;
}

wint_t putwc(wchar_t c, FILE *f) { return fputwc(c, f); }
wint_t putwchar(wchar_t c) { return fputwc(c, stdout); }

int fputws(const wchar_t *s, FILE *f)
{
   for (; *s; s++) if (fputwc(*s, f) == WEOF) return -1;
   return 0;
}

wchar_t *fgetws(wchar_t *s, int n, FILE *f)
{
   int i = 0, c;
   if (n <= 0) return NULL;
   while (i < n - 1)
   {
      c = fgetc(f);
      if (c == EOF) { if (i == 0) return NULL; break; }
      s[i++] = (unsigned char)c;
      if (c == '\n') break;
   }
   s[i] = 0;
   return s;
}

int fwide(FILE *f, int mode) { (void)f; return mode; }

/* formatted wide I/O: the format is narrowed and handled by the byte
   functions (%s = multibyte string, %ls = wide string) */
int vfwprintf(FILE *f, const wchar_t *fmt, va_list ap)
{
   char *nf = narrow(fmt);
   int r;
   if (!nf) return -1;
   r = vfprintf(f, nf, ap);
   free(nf);
   return r;
}

int vwprintf(const wchar_t *fmt, va_list ap) { return vfwprintf(stdout, fmt, ap); }

int vswprintf(wchar_t *s, size_t n, const wchar_t *fmt, va_list ap)
{
   char *nf = narrow(fmt), *buf;
   int r, i;
   if (!nf) return -1;
   buf = malloc(n ? n : 1);
   if (!buf) { free(nf); return -1; }
   r = vsnprintf(buf, n, nf, ap);
   if (n)
   {
      for (i = 0; buf[i]; i++) s[i] = (unsigned char)buf[i];
      s[i] = 0;
   }
   free(buf);
   free(nf);
   return (r < 0 || (size_t)r >= n) ? -1 : r;
}

int fwprintf(FILE *f, const wchar_t *fmt, ...)
{
   va_list ap;
   int r;
   va_start(ap, fmt);
   r = vfwprintf(f, fmt, ap);
   va_end(ap);
   return r;
}

int wprintf(const wchar_t *fmt, ...)
{
   va_list ap;
   int r;
   va_start(ap, fmt);
   r = vfwprintf(stdout, fmt, ap);
   va_end(ap);
   return r;
}

int swprintf(wchar_t *s, size_t n, const wchar_t *fmt, ...)
{
   va_list ap;
   int r;
   va_start(ap, fmt);
   r = vswprintf(s, n, fmt, ap);
   va_end(ap);
   return r;
}

int vfwscanf(FILE *f, const wchar_t *fmt, va_list ap)
{
   char *nf = narrow(fmt);
   int r;
   if (!nf) return EOF;
   r = vfscanf(f, nf, ap);
   free(nf);
   return r;
}

int vwscanf(const wchar_t *fmt, va_list ap) { return vfwscanf(stdin, fmt, ap); }

int vswscanf(const wchar_t *s, const wchar_t *fmt, va_list ap)
{
   char *ns = narrow(s), *nf = narrow(fmt);
   int r = EOF;
   if (ns && nf) r = vsscanf(ns, nf, ap);
   free(ns);
   free(nf);
   return r;
}

int fwscanf(FILE *f, const wchar_t *fmt, ...)
{
   va_list ap;
   int r;
   va_start(ap, fmt);
   r = vfwscanf(f, fmt, ap);
   va_end(ap);
   return r;
}

int wscanf(const wchar_t *fmt, ...)
{
   va_list ap;
   int r;
   va_start(ap, fmt);
   r = vfwscanf(stdin, fmt, ap);
   va_end(ap);
   return r;
}

int swscanf(const wchar_t *s, const wchar_t *fmt, ...)
{
   va_list ap;
   int r;
   va_start(ap, fmt);
   r = vswscanf(s, fmt, ap);
   va_end(ap);
   return r;
}
