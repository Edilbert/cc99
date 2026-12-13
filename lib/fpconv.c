/*
 * conversion between double and decimal text
 */
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>

#include <float.h>

#ifndef __CC99_SHORT__

typedef union { double d; struct { unsigned long hi, lo; } w; } dbits;
#define NDIG 17                 /* significant digits generated */

/* 10^n for n = 1,2,4,...,256 */
static const double pow10_tab[9] = { 1e1, 1e2, 1e4, 1e8, 1e16, 1e32, 1e64, 1e128, 1e256 };

/* x * 10^n */
static double scale10(double x, int n)
{
   int i;
   if (n < 0)
   {
      n = -n;
      for (i = 0; n && i < 9; i++, n >>= 1) if (n & 1) x /= pow10_tab[i];
      while (n > 0) { x /= 1e256; n -= 256; }   /* not reached for doubles */
   }
   else
   {
      for (i = 0; n && i < 9; i++, n >>= 1) if (n & 1) x *= pow10_tab[i];
   }
   return x;
}

/* 17 significant digits of v > 0, returns decimal exponent e: v = d.ddd * 10^e */
static int digits17(double v, char *dig)
{
   int e2, e10, i;
   double x, hd;
   unsigned long hi, lo;
   frexp(v, &e2);
   e10 = (int)((e2 - 1) * 30103L / 100000L);
   if (e2 - 1 < 0 && ((e2 - 1) * 30103L) % 100000L) e10--;
   for (;;)
   {
      if (16 - e10 > 300)
         x = scale10(scale10(v, 300), 16 - e10 - 300);
      else
         x = scale10(v, 16 - e10);
      if (x >= 1e17) { e10++; continue; }
      if (x < 1e16) { e10--; continue; }
      break;
   }
   hd = floor(x / 1e9);
   hi = (unsigned long)hd;
   x -= hd * 1e9;
   if (x < 0) x = 0;
   lo = (unsigned long)(x + 0.5);
   if (lo >= 1000000000UL) { lo -= 1000000000UL; hi++; }
   if (hi >= 100000000UL)
   {
      /* rounding overflow: 10^17 */
      hi = 10000000UL;
      lo = 0;
      e10++;
   }
   for (i = 7; i >= 0; i--) { dig[i] = (char)('0' + hi % 10); hi /= 10; }
   for (i = 16; i >= 8; i--) { dig[i] = (char)('0' + lo % 10); lo /= 10; }
   dig[17] = 0;
   return e10;
}

/* sign, biased exponent and the bits of v as a double */
static void dsplit(double v, int *neg, int *exp2, unsigned long *hi, unsigned long *lo)
{
   dbits u;
   u.d = v;
   *neg = (int)(u.w.hi >> 31);
   *exp2 = (int)((u.w.hi >> 20) & 0x7FF);
   *hi = u.w.hi;
   *lo = u.w.lo;
}

#else  /* double = float: digits from the IEEE 754 library of the ROM */

#define NDIG 9                  /* FDIGITS gives up to 9 correctly rounded digits */

int __rfdig(double x, int n, char *buf);     /* romfp.as9, buf below $8000 */
double __ratof(const char *s, char **end);

static double cur_v;            /* value being formatted */
static int cur_e;               /* its decimal exponent (9 digits) */

/* 9 significant digits of v > 0, returns decimal exponent e: v = d.ddd * 10^e */
static int digits17(double v, char *dig)
{
   char t[12];                  /* on the stack: common RAM */
   int i;
   cur_v = v;
   cur_e = __rfdig(v, NDIG, t);
   for (i = 0; i < NDIG; i++) dig[i] = t[i];
   dig[NDIG] = 0;
   return cur_e;
}

/* x * 10^n (only used by strtod for hexadecimal input: not needed) */
#define scale10(x, n) (x)

static void dsplit(double v, int *neg, int *exp2, unsigned long *hi, unsigned long *lo)
{
   /* as a double: sign, exponent (0x7FF for inf/NaN) and bits */
   unsigned long b, m;
   int e;
   memcpy(&b, &v, 4);
   *neg = (int)(b >> 31);
   e = (int)((b >> 23) & 0xFF);
   m = b & 0x7FFFFFUL;
   if (e == 0xFF) e = 0x7FF;
   else if (e == 0 && m)
   {
      /* subnormal float: normal as a double */
      e = 1;
      while (!(m & 0x800000UL)) { m <<= 1; e--; }
      m &= 0x7FFFFFUL;
      e += 1023 - 127;
   }
   else if (e) e += 1023 - 127;
   *exp2 = e;
   *hi = (b & 0x80000000UL) | ((unsigned long)e << 20) | (m >> 3);
   *lo = (m & 7) << 29;
}

#endif


/* round digit string of length n (keeping n digits) to m digits: returns carry */
#ifdef __CC99_SHORT__
/* round to m digits: ask the library again (no double rounding) */
static int round_digits(char *dig, int m)
{
   char t[12];
   int e2, i;
   if (m >= NDIG || m <= 0) return 0;
   e2 = __rfdig(cur_v, m, t);
   for (i = 0; i < NDIG; i++) dig[i] = i < m ? t[i] : '0';
   return e2 != cur_e;
}
#else
static int round_digits(char *dig, int m)
{
   int i, up;
   if (m >= NDIG) return 0;
   if (m < 0) return 0;
   up = dig[m] > '5';
   if (dig[m] == '5')
   {
      /* exactly half: round to even */
      up = 0;
      for (i = m + 1; i < NDIG; i++) if (dig[i] != '0') { up = 1; break; }
      if (!up) up = m > 0 && ((dig[m - 1] - '0') & 1);
   }
   if (up)
   {
      for (i = m - 1; i >= 0; i--)
      {
         if (dig[i] < '9') { dig[i]++; break; }
         dig[i] = '0';
      }
      if (i < 0)
      {
         /* all nines: 1000... */
         memmove(dig + 1, dig, NDIG - 1);
         dig[0] = '1';
         return 1;
      }
   }
   return 0;
}
#endif

static char *put_exp(char *p, int e, int conv)
{
   *p++ = (conv == 'E' || conv == 'G') ? 'E' : 'e';
   if (e < 0) { *p++ = '-'; e = -e; }
   else *p++ = '+';
   if (e >= 100) { *p++ = (char)('0' + e / 100); e %= 100; }
   *p++ = (char)('0' + e / 10);
   *p++ = (char)('0' + e % 10);
   return p;
}

#define FL_PLUS  2
#define FL_SPACE 4
#define FL_HASH  8

extern void (*__fp_hex_ptr)(unsigned long hi, unsigned long lo, int prec, int conv, int flags, char *p);

/* %a / %A: [-]0xh.hhhp+d (the sign is already in buf) */
void __fmt_hex(unsigned long whi, unsigned long wlo, int prec, int conv, int flags, char *p)
{
   int upper, exp2 = (int)((whi >> 20) & 0x7FF);
   struct { struct { unsigned long hi, lo; } w; } u;
   u.w.hi = whi;
   u.w.lo = wlo;

      /* hexadecimal: [-]0xh.hhhp+d */
      const char *hx = conv == 'A' ? "0123456789ABCDEF" : "0123456789abcdef";
      char nib[14];
      int lead, be, nd = 13, k;
      unsigned long hi = u.w.hi & 0xFFFFFUL, lo = u.w.lo;
      upper = conv == 'A';
      if (exp2 == 0) { lead = 0; be = (hi | lo) ? -1022 : 0; }
      else { lead = 1; be = exp2 - 1023; }
      for (k = 0; k < 5; k++) nib[k] = (char)((hi >> (16 - 4 * k)) & 15);
      for (k = 0; k < 8; k++) nib[5 + k] = (char)((lo >> (28 - 4 * k)) & 15);
      if (prec >= 0 && prec < 13)
      {
         int up = nib[prec] > 8, i;
         if (nib[prec] == 8)
         {
            up = 0;
            for (i = prec + 1; i < 13; i++) if (nib[i]) up = 1;
            if (!up) up = prec > 0 ? (nib[prec - 1] & 1) : (lead & 1);
         }
         if (up)
         {
            for (i = prec - 1; i >= 0; i--) { if (++nib[i] < 16) break; nib[i] = 0; }
            if (i < 0) lead++;
         }
         nd = prec;
      }
      else if (prec < 0)
      {
         while (nd > 0 && nib[nd - 1] == 0) nd--;
      }
      *p++ = '0';
      *p++ = upper ? 'X' : 'x';
      *p++ = hx[lead];
      if (nd > 0 || (flags & FL_HASH)) *p++ = '.';
      for (k = 0; k < nd; k++) *p++ = k < 13 ? hx[(int)nib[k]] : '0';
      *p++ = upper ? 'P' : 'p';
      if (be < 0) { *p++ = '-'; be = -be; }
      else *p++ = '+';
      {
         char t[8];
         int n = 0;
         do { t[n++] = (char)('0' + be % 10); be /= 10; } while (be);
         while (n) *p++ = t[--n];
      }
      *p = 0;
   }

void __fmt_double(double v, int prec, int conv, int flags, char *buf)
{
   static char dig[NDIG + 3];
   char *p = buf;
   int e, i, neg, exp2;
   int upper = conv == 'E' || conv == 'G' || conv == 'F';
   unsigned long whi, wlo;
   dsplit(v, &neg, &exp2, &whi, &wlo);
   if (neg) *p++ = '-';
   else if (flags & FL_PLUS) *p++ = '+';
   else if (flags & FL_SPACE) *p++ = ' ';
   if (exp2 == 0x7FF)
   {
      if ((whi & 0xFFFFF) | wlo) strcpy(p, upper ? "NAN" : "nan");
      else strcpy(p, upper ? "INF" : "inf");
      return;
   }
   if (conv == 'a' || conv == 'A')
   {
      /* linked only if a format string of the program contains %a */
      if (__fp_hex_ptr) __fp_hex_ptr(whi, wlo, prec, conv, flags, p);
      else strcpy(p, "?");
      return;
   }
   if (neg) v = -v;
   if (v == 0)
   {
      for (i = 0; i < NDIG; i++) dig[i] = '0';
      dig[NDIG] = 0;
      e = 0;
   }
   else e = digits17(v, dig);

   if (conv == 'g' || conv == 'G')
   {
      int P = prec ? prec : 1, X = e;
      static char d2[NDIG + 3];
      strcpy(d2, dig);
      if (v != 0 && round_digits(d2, P)) X++;
      if (P > X && X >= -4)
      {
         conv = conv == 'g' ? 'f' : 'F';
         prec = P - 1 - X;
      }
      else
      {
         conv = conv == 'g' ? 'e' : 'E';
         prec = P - 1;
      }
      if (!(flags & FL_HASH))
      {
         /* format, then strip trailing zeros */
         char *start = p, *q, *dot;
         __fmt_double(v, prec, conv, 0, p);
         dot = strchr(start, '.');
         if (dot)
         {
            char *ex = strchr(start, conv == 'e' || conv == 'f' ? 'e' : 'E');
            char tail[8];
            tail[0] = 0;
            if (ex) { strcpy(tail, ex); *ex = 0; }
            q = start + strlen(start) - 1;
            while (*q == '0') *q-- = 0;
            if (*q == '.') *q = 0;
            strcat(start, tail);
         }
         return;
      }
   }
   if (conv == 'e' || conv == 'E')
   {
      if (v != 0 && round_digits(dig, prec + 1)) e++;
      *p++ = dig[0];
      if (prec > 0 || (flags & FL_HASH)) *p++ = '.';
      for (i = 1; i <= prec; i++) *p++ = i < NDIG ? dig[i] : '0';
      p = put_exp(p, e, conv);
      *p = 0;
      return;
   }
   /* f */
   {
      int n = e + 1 + prec;   /* significant digits needed */
      if (v == 0) n = 0;
      if (n < 0)
      {
         /* value < 0.5 * 10^-prec */
         *p++ = '0';
         if (prec > 0 || (flags & FL_HASH)) *p++ = '.';
         for (i = 0; i < prec; i++) *p++ = '0';
         *p = 0;
         return;
      }
      if (n == 0 && v != 0)
      {
         /* only rounding decides: 0.0..0 or 0.0..1 (exact half: even = 0) */
         int up = dig[0] > '5';
         if (dig[0] == '5')
            for (i = 1; i < NDIG; i++) if (dig[i] != '0') { up = 1; break; }
         if (up)
         {
            memmove(dig + 1, dig, NDIG - 1);
            dig[0] = '1';
            e++;
         }
         else
         {
            *p++ = '0';
            if (prec > 0 || (flags & FL_HASH)) *p++ = '.';
            for (i = 0; i < prec; i++) *p++ = '0';
            *p = 0;
            return;
         }
      }
      else if (v != 0 && round_digits(dig, n)) e++;
      if (e < 0) *p++ = '0';
      for (i = 0; i <= e; i++) *p++ = i < NDIG ? dig[i] : '0';
      if (prec > 0 || (flags & FL_HASH)) *p++ = '.';
      for (i = 0; i < prec; i++)
      {
         int j = e + 1 + i;
         *p++ = (j >= 0 && j < NDIG) ? dig[j] : '0';
      }
      *p = 0;
   }
}

#define HEXD (DBL_MANT_DIG / 4)
#define MAXD (DBL_DIG + 3)       /* decimal digits used */

double strtod(const char *nptr, char **endptr)
{
   const char *s = nptr;
   int neg = 0, any = 0, e = 0, nd = 0, ex = 0, eneg = 0, edig = 0;
   double m = 0;
   const char *mstart;
   while (isspace((unsigned char)*s)) s++;
   if (*s == '-') { neg = 1; s++; }
   else if (*s == '+') s++;
   if ((s[0] | 32) == 'i' && (s[1] | 32) == 'n' && (s[2] | 32) == 'f')
   {
      s += 3;
      if ((s[0] | 32) == 'i' && (s[1] | 32) == 'n' && (s[2] | 32) == 'i' &&
          (s[3] | 32) == 't' && (s[4] | 32) == 'y') s += 5;
      if (endptr) *endptr = (char *)s;
      return neg ? -HUGE_VAL : HUGE_VAL;
   }
   if ((s[0] | 32) == 'n' && (s[1] | 32) == 'a' && (s[2] | 32) == 'n')
   {
      s += 3;
      if (*s == '(')
      {
         const char *t = s + 1;
         while (isalnum((unsigned char)*t) || *t == '_') t++;
         if (*t == ')') s = t + 1;
      }
      if (endptr) *endptr = (char *)s;
      return NAN;
   }
   if (s[0] == '0' && (s[1] | 32) == 'x' &&
       (isxdigit((unsigned char)s[2]) || (s[2] == '.' && isxdigit((unsigned char)s[3]))))
   {
      /* hexadecimal floating constant: HEXD digits exact, one more for rounding */
      int nx = 0, sticky = 0, last = -1, dot = 0;
      long be = 0;
      s += 2;
      for (;; s++)
      {
         int d;
         if (*s == '.' && !dot) { dot = 1; continue; }
         if (!isxdigit((unsigned char)*s)) break;
         d = isdigit((unsigned char)*s) ? *s - '0' : (*s | 32) - 'a' + 10;
         if (nx == 0 && d == 0) { if (dot) be -= 4; continue; }
         if (nx < HEXD) { m = m * 16 + d; nx++; if (dot) be -= 4; }
         else if (nx == HEXD) { last = d; nx++; if (dot) be -= 4; }
         else { if (d) sticky = 1; if (!dot) be += 4; }
      }
      if (last >= 0) { m = m * 16 + (last + (sticky ? 0.5 : 0)); }
      if ((*s | 32) == 'p')
      {
         const char *t = s + 1;
         int en = 0;
         long x = 0;
         if (*t == '-') { en = 1; t++; }
         else if (*t == '+') t++;
         if (isdigit((unsigned char)*t))
         {
            for (; isdigit((unsigned char)*t); t++) if (x < 100000L) x = x * 10 + (*t - '0');
            s = t;
            be += en ? -x : x;
         }
      }
      if (endptr) *endptr = (char *)s;
      if (be > 5000) be = 5000;
      if (be < -5000) be = -5000;
      if (m != 0)
      {
         m = ldexp(m, (int)be);
         if (m == 0 || m == HUGE_VAL) errno = ERANGE;
      }
      return neg ? -m : m;
   }
   mstart = s;
   for (; isdigit((unsigned char)*s); s++)
   {
      any = 1;
      if (nd < MAXD) { m = m * 10 + (*s - '0'); if (m) nd++; }
      else e++;
   }
   if (*s == '.')
   {
      s++;
      for (; isdigit((unsigned char)*s); s++)
      {
         any = 1;
         if (nd < MAXD) { m = m * 10 + (*s - '0'); if (m) nd++; e--; }
      }
   }
   if (!any)
   {
      if (endptr) *endptr = (char *)nptr;
      return 0;
   }
   edig = e;
   if (*s == 'e' || *s == 'E')
   {
      const char *t = s + 1;
      if (*t == '-') { eneg = 1; t++; }
      else if (*t == '+') t++;
      if (isdigit((unsigned char)*t))
      {
         for (; isdigit((unsigned char)*t); t++) if (ex < 5000) ex = ex * 10 + (*t - '0');
         s = t;
         e += eneg ? -ex : ex;
      }
   }
   if (endptr) *endptr = (char *)s;
#ifdef __CC99_SHORT__
   {
      /* decimal number: correctly rounded by ATOF of the ROM library;
         the text is copied to the stack (common RAM, below $8000) */
      char buf[48], *e2;
      int n = 0;
      const char *t = mstart;
      double r;
      if (*t == '.') buf[n++] = '0';
      while (t < s && n < 47) buf[n++] = *t++;
      buf[n] = 0;
      r = __ratof(buf, &e2);
      if (m != 0 && (r == 0 || r == HUGE_VAL)) errno = ERANGE;
      return neg ? -r : r;
   }
#endif
   if (m != 0)
   {
      if (e < -330) m = 0;
      else if (e > 330) m = HUGE_VAL;
      else if (e < -300) m = scale10(scale10(m, -300), e + 300);
      else m = scale10(m, e);
      if (m == HUGE_VAL || m == 0) errno = ERANGE;
   }
   return neg ? -m : m;
}

float strtof(const char *nptr, char **endptr) { return (float)strtod(nptr, endptr); }
long double strtold(const char *nptr, char **endptr) { return strtod(nptr, endptr); }

/* hooks for printf / scanf, linked only when the program uses floating point */
char *__fp_printf(char *ap, int prec, int conv, int flags, char *buf)
{
   __fmt_double(*(double *)ap, prec, conv, flags, buf);
   return ap + sizeof(double);
}

int __fp_scanf(const char *buf, void *dst, int lng)
{
   char *end;
   double v = strtod(buf, &end);
   if (end == buf) return 0;
   if (lng) *(double *)dst = v;
   else *(float *)dst = (float)v;
   return 1;
}
