/*
 * long long support: conversions, <stdlib.h> and <inttypes.h> functions
 */
#include <stdlib.h>
#include <inttypes.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

/* digits of u in base, returns length */
static int ull_digits(unsigned long long u, int base, int upper, char *buf)
{
   const char *dig = upper ? "0123456789ABCDEF" : "0123456789abcdef";
   char tmp[24];
   int n = 0, i;
   while (u > 0xFFFFFFFFULL)
   {
      unsigned long long q = u / (unsigned)base;
      tmp[n++] = dig[(int)(u - q * (unsigned)base)];
      u = q;
   }
   {
      unsigned long v = (unsigned long)u;
      do { tmp[n++] = dig[(int)(v % (unsigned)base)]; v /= (unsigned)base; } while (v);
   }
   for (i = 0; i < n; i++) buf[i] = tmp[n - 1 - i];
   buf[n] = 0;
   return n;
}

/* printf hook (%lld ...), linked only if the program uses long long */
char *__ll_printf(char *ap, int base, int sgn, int upper, char *buf, int *neg)
{
   unsigned long long u = *(unsigned long long *)ap;
   *neg = 0;
   if (sgn && (long long)u < 0) { *neg = 1; u = 0 - u; }
   ull_digits(u, base, upper, buf);
   return ap + 8;
}

static unsigned long long conv_ull(const char *nptr, char **endptr, int base, int *ovf, int *neg)
{
   const char *s = nptr;
   unsigned long long v = 0, lim;
   int any = 0, d, lr;
   *ovf = 0;
   *neg = 0;
   while (isspace((unsigned char)*s)) s++;
   if (*s == '-') { *neg = 1; s++; }
   else if (*s == '+') s++;
   if ((base == 0 || base == 16) && s[0] == '0' && (s[1] | 32) == 'x' && isxdigit((unsigned char)s[2]))
   {
      s += 2;
      base = 16;
   }
   else if (base == 0) base = s[0] == '0' ? 8 : 10;
   lim = ULLONG_MAX / (unsigned)base;
   lr = (int)(ULLONG_MAX % (unsigned)base);
   for (;; s++)
   {
      if (isdigit((unsigned char)*s)) d = *s - '0';
      else if (isalpha((unsigned char)*s)) d = (*s | 32) - 'a' + 10;
      else break;
      if (d >= base) break;
      any = 1;
      if (v > lim || (v == lim && d > lr)) *ovf = 1;
      else v = v * (unsigned)base + (unsigned)d;
   }
   if (endptr) *endptr = (char *)(any ? s : nptr);
   return v;
}

unsigned long long strtoull(const char *nptr, char **endptr, int base)
{
   int ovf, neg;
   unsigned long long v = conv_ull(nptr, endptr, base, &ovf, &neg);
   if (ovf) { errno = ERANGE; return ULLONG_MAX; }
   return neg ? 0 - v : v;
}

long long strtoll(const char *nptr, char **endptr, int base)
{
   int ovf, neg;
   unsigned long long v = conv_ull(nptr, endptr, base, &ovf, &neg);
   if (neg)
   {
      if (ovf || v > (unsigned long long)LLONG_MAX + 1) { errno = ERANGE; return LLONG_MIN; }
      return (long long)(0 - v);
   }
   if (ovf || v > LLONG_MAX) { errno = ERANGE; return LLONG_MAX; }
   return (long long)v;
}

long long atoll(const char *nptr) { return strtoll(nptr, NULL, 10); }
long long llabs(long long j) { return j < 0 ? -j : j; }

lldiv_t lldiv(long long numer, long long denom)
{
   lldiv_t r;
   r.quot = numer / denom;
   r.rem = numer % denom;
   return r;
}

intmax_t imaxabs(intmax_t j) { return j < 0 ? -j : j; }

imaxdiv_t imaxdiv(intmax_t numer, intmax_t denom)
{
   imaxdiv_t r;
   r.quot = numer / denom;
   r.rem = numer % denom;
   return r;
}

intmax_t strtoimax(const char *nptr, char **endptr, int base) { return strtoll(nptr, endptr, base); }
uintmax_t strtoumax(const char *nptr, char **endptr, int base) { return strtoull(nptr, endptr, base); }

/* scanf hook (%lld ...), linked only if the program uses long long */
int __ll_scanf(const char *buf, void *dst, int sgn, int base)
{
   char *end;
   unsigned long long v;
   if (sgn) v = (unsigned long long)strtoll(buf, &end, base);
   else v = strtoull(buf, &end, base);
   if (end == buf) return 0;
   *(unsigned long long *)dst = v;
   return 1;
}
