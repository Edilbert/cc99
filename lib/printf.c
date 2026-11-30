/*
 * printf family
 */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

/* set by the compiler when the program uses floating point */
extern char *(*__fp_printf_ptr)(char *ap, int prec, int conv, int flags, char *buf);

#define FL_MINUS 1
#define FL_PLUS  2
#define FL_SPACE 4
#define FL_HASH  8
#define FL_ZERO  16

static int out_count;

static void out(FILE *f, int c)
{
   fputc(c, f);
   out_count++;
}

static void pad(FILE *f, int c, int n)
{
   while (n-- > 0) out(f, c);
}

static int ulong_digits(unsigned long v, int base, int upper, char *buf)
{
   const char *dig = upper ? "0123456789ABCDEF" : "0123456789abcdef";
   char tmp[12];
   int n = 0, i;
   do { tmp[n++] = dig[(int)(v % base)]; v /= base; } while (v);
   for (i = 0; i < n; i++) buf[i] = tmp[n - 1 - i];
   buf[n] = 0;
   return n;
}

/* long long conversion, linked only if the program uses long long */
extern char *(*__ll_printf_ptr)(char *ap, int base, int sgn, int upper, char *buf, int *neg);

int vfprintf(FILE *f, const char *fmt, va_list ap)
{
   char buf[352];
   out_count = 0;
   for (; *fmt; fmt++)
   {
      int flags = 0, width = 0, prec = -1, lng = 0, len;
      char *s, prefix[3];
      int plen = 0;
      if (*fmt != '%') { out(f, *fmt); continue; }
      fmt++;
      for (;; fmt++)
      {
         if (*fmt == '-') flags |= FL_MINUS;
         else if (*fmt == '+') flags |= FL_PLUS;
         else if (*fmt == ' ') flags |= FL_SPACE;
         else if (*fmt == '#') flags |= FL_HASH;
         else if (*fmt == '0') flags |= FL_ZERO;
         else break;
      }
      if (*fmt == '*')
      {
         width = va_arg(ap, int);
         if (width < 0) { flags |= FL_MINUS; width = -width; }
         fmt++;
      }
      else while (*fmt >= '0' && *fmt <= '9') width = width * 10 + *fmt++ - '0';
      if (*fmt == '.')
      {
         fmt++;
         prec = 0;
         if (*fmt == '*') { prec = va_arg(ap, int); fmt++; }
         else while (*fmt >= '0' && *fmt <= '9') prec = prec * 10 + *fmt++ - '0';
      }
      /* length modifiers: lng = -2 hh, -1 h, 0 int, 1 l, 3 ll/j, 2 L */
      if (*fmt == 'h') { fmt++; lng = -1; if (*fmt == 'h') { fmt++; lng = -2; } }
      else if (*fmt == 'l') { lng = 1; fmt++; if (*fmt == 'l') { lng = 3; fmt++; } }
      else if (*fmt == 'L') { lng = 2; fmt++; }
      else if (*fmt == 'j' || *fmt == 'q') { lng = 3; fmt++; }
      else if (*fmt == 'z' || *fmt == 't') fmt++;
#ifdef __CC99_SHORT__
      if (lng == 3) lng = 1;    /* long long = long */
#endif
      s = buf;
      switch (*fmt)
      {
         case 'd': case 'i': case 'u': case 'o': case 'x': case 'X':
         {
            int base = *fmt == 'o' ? 8 : (*fmt == 'x' || *fmt == 'X') ? 16 : 10;
            int sgn = *fmt == 'd' || *fmt == 'i';
            int neg = 0, zero;
            if (lng == 3)
            {
               if (__ll_printf_ptr) ap = __ll_printf_ptr(ap, base, sgn, *fmt == 'X', buf, &neg);
               else { ap += 8; strcpy(buf, "?"); }
               len = strlen(buf);
               zero = len == 1 && buf[0] == '0';
            }
            else
            {
               unsigned long u;
               if (sgn)
               {
                  long v = lng == 1 ? va_arg(ap, long) : (long)va_arg(ap, int);
                  if (lng == -2) v = (signed char)v;
                  neg = v < 0;
                  u = neg ? 0UL - (unsigned long)v : (unsigned long)v;
               }
               else
               {
                  u = lng == 1 ? va_arg(ap, unsigned long) : (unsigned long)va_arg(ap, unsigned);
                  if (lng == -2) u = (unsigned char)u;
               }
               len = ulong_digits(u, base, *fmt == 'X', buf);
               zero = u == 0;
            }
            if (sgn)
            {
               if (neg) prefix[plen++] = '-';
               else if (flags & FL_PLUS) prefix[plen++] = '+';
               else if (flags & FL_SPACE) prefix[plen++] = ' ';
            }
            if (prec == 0 && zero) len = 0;
            if ((flags & FL_HASH) && !zero && base == 16) { prefix[plen++] = '0'; prefix[plen++] = *fmt; }
            if ((flags & FL_HASH) && base == 8 && (prec <= len) && !(len && buf[0] == '0'))
            {
               if (prec < len + 1) prec = len + 1;
            }
         {
            int zeros = prec > len ? prec - len : 0;
            int total = plen + zeros + len;
            if (prec < 0 && (flags & FL_ZERO) && !(flags & FL_MINUS) && width > total)
            {
               zeros += width - total;
               total = width;
            }
            if (!(flags & FL_MINUS)) pad(f, ' ', width - total);
            { int i; for (i = 0; i < plen; i++) out(f, prefix[i]); }
            pad(f, '0', zeros);
            { int i; for (i = 0; i < len; i++) out(f, buf[i]); }
            if (flags & FL_MINUS) pad(f, ' ', width - total);
            break;
         }
         }
         case 'p':
         {
            unsigned u = (unsigned)va_arg(ap, void *);
            len = ulong_digits(u, 16, 0, buf + 1);
            /* 4 hex digits */
            {
               char tmp[8];
               int i;
               strcpy(tmp, buf + 1);
               for (i = 0; i < 4 - len; i++) buf[i] = '0';
               strcpy(buf + i, tmp);
               len = 4;
            }
            {
               int total = 2 + len;
               if (!(flags & FL_MINUS)) pad(f, ' ', width - total);
               out(f, '0'); out(f, 'x');
               { int i; for (i = 0; i < len; i++) out(f, buf[i]); }
               if (flags & FL_MINUS) pad(f, ' ', width - total);
            }
            break;
         }
         case 'c':
            buf[0] = (char)va_arg(ap, int);
            len = 1;
            goto string;
         case 's':
            if (lng == 1)
            {
               /* wide string: narrow each character */
               int *w = va_arg(ap, int *);
               len = 0;
               if (!w) { s = "(null)"; while (s[len] && (prec < 0 || len < prec)) len++; goto string; }
               while (w[len] && (prec < 0 || len < prec) && len < (int)sizeof(buf)) { buf[len] = (char)w[len]; len++; }
               goto string;
            }
            s = va_arg(ap, char *);
            if (!s) s = "(null)";
            len = 0;
            while (s[len] && (prec < 0 || len < prec)) len++;
         string:
            if (!(flags & FL_MINUS)) pad(f, ' ', width - len);
            { int i; for (i = 0; i < len; i++) out(f, s[i]); }
            if (flags & FL_MINUS) pad(f, ' ', width - len);
            break;
         case 'e': case 'E': case 'f': case 'F': case 'g': case 'G': case 'a': case 'A':
         {
            char *p;
            if (prec < 0 && *fmt != 'a' && *fmt != 'A') prec = 6;
            if (prec > 300) prec = 300;
            if (__fp_printf_ptr) ap = __fp_printf_ptr(ap, prec, *fmt, flags, buf);
            else { ap += 8; strcpy(buf, "?"); }
            p = buf;
            len = strlen(buf);
            if ((flags & FL_ZERO) && !(flags & FL_MINUS) && len < width &&
                ((buf[len - 1] >= '0' && buf[len - 1] <= '9') || *fmt == 'a' || *fmt == 'A') &&
                strchr(buf, 'n') == NULL && strchr(buf, 'N') == NULL)
            {
               /* zero padding after the sign (and 0x) */
               int sign = (*p == '-' || *p == '+' || *p == ' ');
               if (sign) out(f, *p++);
               if (*fmt == 'a' || *fmt == 'A') { out(f, *p++); out(f, *p++); }
               pad(f, '0', width - len);
               for (; *p; p++) out(f, *p);
               break;
            }
            s = buf;
            goto string;
         }
         case 'n':
         {
            void *np = va_arg(ap, void *);
            if (lng == 1) *(long *)np = out_count;
            else if (lng == 3) { long *lp = np; lp[0] = 0; lp[1] = out_count; }
            else if (lng == -2) *(char *)np = (char)out_count;
            else *(int *)np = out_count;
            break;
         }
         case '%':
            out(f, '%');
            break;
         default:
            if (!*fmt) return out_count;
            out(f, '%');
            out(f, *fmt);
            break;
      }
   }
   return out_count;
}

int vprintf(const char *fmt, va_list ap) { return vfprintf(stdout, fmt, ap); }

int printf(const char *fmt, ...)
{
   va_list ap;
   int n;
   va_start(ap, fmt);
   n = vfprintf(stdout, fmt, ap);
   va_end(ap);
   return n;
}

int fprintf(FILE *f, const char *fmt, ...)
{
   va_list ap;
   int n;
   va_start(ap, fmt);
   n = vfprintf(f, fmt, ap);
   va_end(ap);
   return n;
}

int vsnprintf(char *s, size_t n, const char *fmt, va_list ap)
{
   FILE f;
   int r;
   f.fd = -1;
   f.flags = 4;
   f.ungot = -1;
   f.str = s;
   f.room = n ? n : 1;      /* room left, including the terminating 0 */
   if (!n) f.str = NULL;
   r = vfprintf(&f, fmt, ap);
   if (n) *f.str = 0;
   return r;
}

int snprintf(char *s, size_t n, const char *fmt, ...)
{
   va_list ap;
   int r;
   va_start(ap, fmt);
   r = vsnprintf(s, n, fmt, ap);
   va_end(ap);
   return r;
}

int vsprintf(char *s, const char *fmt, va_list ap)
{
   FILE f;
   int n;
   f.fd = -1;
   f.flags = 4;
   f.ungot = -1;
   f.str = s;
   f.room = 0;              /* unlimited */
   n = vfprintf(&f, fmt, ap);
   *f.str = 0;
   return n;
}

int sprintf(char *s, const char *fmt, ...)
{
   va_list ap;
   int n;
   va_start(ap, fmt);
   n = vsprintf(s, fmt, ap);
   va_end(ap);
   return n;
}
