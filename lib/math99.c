/*
 * C99 additions to the math library (double precision, single with --short)
 */
#include <math.h>
#include <errno.h>
#include <float.h>

#define LN2     0.69314718055994530942
#define LOG2E   1.44269504088896340736
#define PI      3.14159265358979323846
#define TWO52   (1.0 / DBL_EPSILON)       /* 2^52, with --short 2^23 */
#ifndef __CC99_SHORT__
#define SPLIT     134217729.0
#define BIG       1e150
#define SMALL     1e-280
#define ERFC_MAX  27.3
#define GAMMA_MAX 171.7
#else
#define SPLIT     4097.0
#define BIG       1e18
#define SMALL     1e-30
#define ERFC_MAX  10.1
#define GAMMA_MAX 35.1
#endif

#ifndef __CC99_SHORT__

typedef union { double d; struct { unsigned long hi, lo; } w; } dbits;
typedef union { float f; unsigned long w; } fbits;


static double mk(unsigned long hi, unsigned long lo)
{
   dbits u;
   u.w.hi = hi;
   u.w.lo = lo;
   return u.d;
}

/* ---------------- classification ---------------- */

int __fpclassify(double x)
{
   dbits u;
   unsigned e;
   u.d = x;
   e = (unsigned)((u.w.hi >> 20) & 0x7FF);
   if (e == 0x7FF) return ((u.w.hi & 0xFFFFFUL) | u.w.lo) ? FP_NAN : FP_INFINITE;
   if (e == 0) return ((u.w.hi & 0xFFFFFUL) | u.w.lo) ? FP_SUBNORMAL : FP_ZERO;
   return FP_NORMAL;
}

int __fpclassifyf(float x)
{
   fbits u;
   unsigned e;
   u.f = x;
   e = (unsigned)((u.w >> 23) & 0xFF);
   if (e == 0xFF) return (u.w & 0x7FFFFFUL) ? FP_NAN : FP_INFINITE;
   if (e == 0) return (u.w & 0x7FFFFFUL) ? FP_SUBNORMAL : FP_ZERO;
   return FP_NORMAL;
}

int __signbit(double x)
{
   dbits u;
   u.d = x;
   return (u.w.hi & 0x80000000UL) != 0;
}

/* ---------------- manipulation ---------------- */

double copysign(double x, double y)
{
   dbits a, b;
   a.d = x;
   b.d = y;
   a.w.hi = (a.w.hi & 0x7FFFFFFFUL) | (b.w.hi & 0x80000000UL);
   return a.d;
}

double nan(const char *tagp)
{
   (void)tagp;
   return mk(0x7FF80000UL, 0);
}

double nextafter(double x, double y)
{
   dbits u;
   if (x != x || y != y) return x + y;
   if (x == y) return y;
   if (x == 0)
   {
      u.w.hi = __signbit(y) ? 0x80000000UL : 0;
      u.w.lo = 1;
      return u.d;
   }
   u.d = x;
   if ((x < y) == (x > 0))
   {
      /* away from zero: increment magnitude */
      if (++u.w.lo == 0) u.w.hi++;
   }
   else
   {
      if (u.w.lo-- == 0) u.w.hi--;
   }
   if (__fpclassify(u.d) == FP_INFINITE) errno = ERANGE;
   return u.d;
}

#else

typedef union { float f; unsigned long w; } fbits;

static unsigned long fb_(double x) { fbits u; u.f = x; return u.w; }
static double bf_(unsigned long w) { fbits u; u.w = w; return u.f; }

int __fpclassifyf(float x)
{
   unsigned long w = fb_(x);
   unsigned e = (unsigned)((w >> 23) & 0xFF);
   if (e == 0xFF) return (w & 0x7FFFFFUL) ? FP_NAN : FP_INFINITE;
   if (e == 0) return (w & 0x7FFFFFUL) ? FP_SUBNORMAL : FP_ZERO;
   return FP_NORMAL;
}

int __fpclassify(double x) { return __fpclassifyf(x); }
int __signbit(double x) { return (fb_(x) & 0x80000000UL) != 0; }

double copysign(double x, double y)
{
   return bf_((fb_(x) & 0x7FFFFFFFUL) | (fb_(y) & 0x80000000UL));
}

double nan(const char *tagp)
{
   (void)tagp;
   return bf_(0x7FC00000UL);
}

double nextafter(double x, double y)
{
   unsigned long w;
   if (x != x || y != y) return x + y;
   if (x == y) return y;
   if (x == 0) return bf_((__signbit(y) ? 0x80000000UL : 0) | 1);
   w = fb_(x);
   if ((x < y) == (x > 0)) w++;
   else w--;
   if (__fpclassify(bf_(w)) == FP_INFINITE) errno = ERANGE;
   return bf_(w);
}

#endif

double nexttoward(double x, long double y) { return nextafter(x, (double)y); }

#ifndef __CC99_SHORT__
int ilogb(double x)
{
   dbits u;
   int e;
   u.d = x;
   e = (int)((u.w.hi >> 20) & 0x7FF);
   if (e == 0x7FF) return ((u.w.hi & 0xFFFFFUL) | u.w.lo) ? FP_ILOGBNAN : 32767;
   if (e == 0)
   {
      if (x == 0) { errno = EDOM; return FP_ILOGB0; }
      frexp(x, &e);
      return e - 1;
   }
   return e - 1023;
}
#else
int ilogb(double x)
{
   unsigned long w = fb_(x);
   int e = (int)((w >> 23) & 0xFF);
   if (e == 0xFF) return (w & 0x7FFFFFUL) ? FP_ILOGBNAN : 32767;
   if (e == 0)
   {
      if (x == 0) { errno = EDOM; return FP_ILOGB0; }
      frexp(x, &e);
      return e - 1;
   }
   return e - 127;
}
#endif

double logb(double x)
{
   int c = __fpclassify(x);
   if (c == FP_NAN) return x;
   if (c == FP_INFINITE) return fabs(x);
   if (c == FP_ZERO) { errno = ERANGE; return -HUGE_VAL; }
   return (double)ilogb(x);
}

double scalbn(double x, int n) { return ldexp(x, n); }

double scalbln(double x, long n)
{
   if (n > 5000) n = 5000;
   if (n < -5000) n = -5000;
   return ldexp(x, (int)n);
}

/* ---------------- rounding ---------------- */

double trunc(double x)
{
   double t;
   modf(x, &t);
   return t;
}

double rint(double x)
{
   double a = fabs(x);
   if (a < TWO52)
   {
      a = (a + TWO52) - TWO52;      /* rounds to nearest even */
      return copysign(a, x);
   }
   return x;
}

double nearbyint(double x) { return rint(x); }

double round(double x)
{
   double a = fabs(x), t;
   if (a >= TWO52 || x != x) return x;
   t = floor(a);
   if (a - t >= 0.5) t += 1;
   return copysign(t, x);
}

long lround(double x) { return (long)round(x); }
long lrint(double x) { return (long)rint(x); }
long long llround(double x) { return (long long)round(x); }
long long llrint(double x) { return (long long)rint(x); }

/* ---------------- remainder ---------------- */

double remainder(double x, double p)
{
   int sx;
   double half;
   if (x != x || p != p) return x + p;
   if (p == 0 || __fpclassify(x) == FP_INFINITE) { errno = EDOM; return nan(""); }
   p = fabs(p);
   sx = __signbit(x);
   if (p <= DBL_MAX / 2) x = fmod(x, p + p);
   x = fabs(x);
   if (p < 2 * DBL_MIN)
   {
      if (x + x > p) { x -= p; if (x + x >= p) x -= p; }
   }
   else
   {
      half = 0.5 * p;
      if (x > half) { x -= p; if (x >= half) x -= p; }
   }
   return sx ? -x : x;
}

double remquo(double x, double y, int *quo)
{
   double r = remainder(x, y), q;
   long n;
   q = (x - r) / y;
   q = fmod(fabs(rint(q)), 128.0);
   n = (long)q;
   *quo = (int)(((x < 0) != (y < 0)) ? -n : n);
   return r;
}

/* ---------------- min / max / difference ---------------- */

double fdim(double x, double y)
{
   if (x != x || y != y) return x + y;
   return x > y ? x - y : 0.0;
}

double fmax(double x, double y)
{
   if (x != x) return y;
   if (y != y) return x;
   return x > y ? x : y;
}

double fmin(double x, double y)
{
   if (x != x) return y;
   if (y != y) return x;
   return x < y ? x : y;
}

/* fused multiply-add: error free product and sum (Dekker / Knuth) */
static void two_prod(double a, double b, double *p, double *e)
{
   double c = SPLIT;            /* 2^27 + 1, with --short 2^12 + 1 */
   double t, ah, al, bh, bl;
   *p = a * b;
   t = c * a; ah = t - (t - a); al = a - ah;
   t = c * b; bh = t - (t - b); bl = b - bh;
   *e = ((ah * bh - *p) + ah * bl + al * bh) + al * bl;
}

double fma(double x, double y, double z)
{
   double p, e, s, v, t;
   if (__fpclassify(x) != FP_NORMAL || __fpclassify(y) != FP_NORMAL ||
       fabs(x) > BIG || fabs(y) > BIG || fabs(x * y) < SMALL)
      return x * y + z;
   two_prod(x, y, &p, &e);
   s = p + z;
   v = s - p;
   t = (p - (s - v)) + (z - v);
   return s + (t + e);
}

/* ---------------- exponential and logarithm ---------------- */

double exp2(double x)
{
   double i, f;
   if (x != x) return x;
   if (x > DBL_MAX_EXP) { errno = ERANGE; return HUGE_VAL; }
   if (x < DBL_MIN_EXP - DBL_MANT_DIG - 2) return 0;
   i = floor(x);
   f = x - i;
   if (f == 0) return ldexp(1.0, (int)i);
   return ldexp(exp(f * LN2), (int)i);
}

double expm1(double x)
{
   double s, t;
   int i;
   if (x != x) return x;
   if (fabs(x) < 0.5)
   {
      /* Taylor series without the constant term */
      s = t = x;
      for (i = 2; i < 30; i++)
      {
         t *= x / i;
         s += t;
         if (fabs(t) < 0.1 * DBL_EPSILON * fabs(s)) break;
      }
      return s;
   }
   if (x < -40) return -1.0;
   return exp(x) - 1.0;
}

double log1p(double x)
{
   double u;
   if (x != x) return x;
   if (x == -1) { errno = ERANGE; return -HUGE_VAL; }
   if (x < -1) { errno = EDOM; return nan(""); }
   u = 1.0 + x;
   if (u == 1.0) return x;
   if (__fpclassify(u) == FP_INFINITE) return u;
   return log(u) * x / (u - 1.0);
}

double log2(double x)
{
   double m;
   int e;
   if (x != x || x <= 0 || __fpclassify(x) == FP_INFINITE) return log(x) * LOG2E;
   m = frexp(x, &e);
   if (m == 0.5) return (double)(e - 1);
   if (m < 0.70710678118654752440) { m *= 2; e--; }
   return e + log(m) * LOG2E;
}

double cbrt(double x)
{
   double y, a;
   int e, i;
   if (x == 0 || x != x || __fpclassify(x) == FP_INFINITE) return x;
   a = fabs(x);
   /* first guess from the exponent, then Newton iterations */
   frexp(a, &e);
   y = ldexp(1.0, e / 3);
   for (i = 0; i < 100; i++)
   {
      double ny = y - (y * y * y - a) / (3 * y * y);
      if (ny == y) break;
      y = ny;
   }
   /* final correction: pick the closest of y and its neighbours */
   {
      double lo = nextafter(y, 0), hi = nextafter(y, HUGE_VAL);
      double ey = fabs(y * y * y - a), el = fabs(lo * lo * lo - a), eh = fabs(hi * hi * hi - a);
      if (el < ey) { y = lo; ey = el; }
      if (eh < ey) y = hi;
   }
   return x < 0 ? -y : y;
}

double hypot(double x, double y)
{
   double a = fabs(x), b = fabs(y), t;
   if (__fpclassify(a) == FP_INFINITE || __fpclassify(b) == FP_INFINITE) return HUGE_VAL;
   if (a != a || b != b) return a + b;
   if (a < b) { t = a; a = b; b = t; }
   if (a == 0) return 0;
   t = b / a;
   return a * sqrt(1 + t * t);
}

/* ---------------- inverse hyperbolic functions ---------------- */

double asinh(double x)
{
   double a = fabs(x), r;
   if (x != x || __fpclassify(x) == FP_INFINITE) return x;
   if (a > 1e8) r = log(a) + LN2;
   else if (a < 0.5) r = log1p(a + a * a / (1 + sqrt(1 + a * a)));
   else r = log(a + sqrt(a * a + 1));
   return x < 0 ? -r : r;
}

double acosh(double x)
{
   if (x != x) return x;
   if (x < 1) { errno = EDOM; return nan(""); }
   if (x > 1e8) return log(x) + LN2;
   if (x < 2) { double t = x - 1; return log1p(t + sqrt(2 * t + t * t)); }
   return log(x + sqrt(x * x - 1));
}

double atanh(double x)
{
   double a = fabs(x), r;
   if (x != x) return x;
   if (a > 1) { errno = EDOM; return nan(""); }
   if (a == 1) { errno = ERANGE; return x > 0 ? HUGE_VAL : -HUGE_VAL; }
   r = 0.5 * log1p(2 * a / (1 - a));
   return x < 0 ? -r : r;
}

/* ---------------- error and gamma functions ---------------- */

/* erf by the series 2/sqrt(pi) exp(-x^2) sum 2^n x^(2n+1) / (1*3*...*(2n+1)) */
static double erf_series(double x)
{
   double x2 = x * x, t = x, s = x;
   int n;
   for (n = 1; n < 200; n++)
   {
      t *= 2 * x2 / (2 * n + 1);
      s += t;
      if (t < 0.1 * DBL_EPSILON * s) break;
   }
   return 1.12837916709551257390 * exp(-x2) * s;
}

/* erfc for x >= 2 by the continued fraction (modified Lentz) */
static double erfc_cf(double x)
{
   double f, c, d, delta, an, bn = x;
   int n;
   f = bn;
   c = bn;
   d = 0;
   for (n = 1; n < 500; n++)
   {
      an = n * 0.5;
      d = bn + an * d;
      if (d == 0) d = 1e-300;
      c = bn + an / c;
      if (c == 0) c = 1e-300;
      d = 1 / d;
      delta = c * d;
      f *= delta;
      if (fabs(delta - 1) < DBL_EPSILON) break;
   }
   return exp(-x * x) / (f * 1.77245385090551602730);
}

double erf(double x)
{
   double a = fabs(x), r;
   if (x != x) return x;
   if (a > 6) return x > 0 ? 1.0 : -1.0;
   if (a < 2) r = erf_series(a);
   else r = 1 - erfc_cf(a);
   return x < 0 ? -r : r;
}

double erfc(double x)
{
   if (x != x) return x;
   if (x < 2) return 1 - erf(x);
   if (x > ERFC_MAX) { errno = ERANGE; return 0; }
   return erfc_cf(x);
}

/* Lanczos approximation, g = 7, n = 9 */
static const double lanczos[9] = {
   0.99999999999980993, 676.5203681218851, -1259.1392167224028,
   771.32342877765313, -176.61502916214059, 12.507343278686905,
   -0.13857109526572012, 9.9843695780195716e-6, 1.5056327351493116e-7
};

/* log(gamma(x)) for x >= 0.5 */
static double lgamma_pos(double x)
{
   double a, t;
   int i;
   x -= 1;
   a = lanczos[0];
   t = x + 7.5;
   for (i = 1; i < 9; i++) a += lanczos[i] / (x + i);
   return 0.91893853320467274178 + (x + 0.5) * log(t) - t + log(a);
}

/* gamma(x) for 1 <= x < 2 (Lanczos) */
static double gamma12(double x)
{
   double a, t;
   int i;
   x -= 1;
   a = lanczos[0];
   t = x + 7.5;
   for (i = 1; i < 9; i++) a += lanczos[i] / (x + i);
   return 2.50662827463100050242 * pow(t, x + 0.5) * exp(-t) * a;
}

double tgamma(double x)
{
   double r;
   if (x != x) return x;
   if (x == 0) { errno = ERANGE; return __signbit(x) ? -HUGE_VAL : HUGE_VAL; }
   if (x < 0 && floor(x) == x) { errno = EDOM; return nan(""); }
   if (__fpclassify(x) == FP_INFINITE) { if (x < 0) { errno = EDOM; return nan(""); } return x; }
   if (x > GAMMA_MAX) { errno = ERANGE; return HUGE_VAL; }
   if (x == floor(x) && x <= 23)
   {
      /* exact factorial */
      double f = 1;
      int i;
      for (i = 2; i < (int)x; i++) f *= i;
      return f;
   }
   if (x < 0.5)
   {
      /* reflection: gamma(x) = pi / (sin(pi x) gamma(1 - x)) */
      return PI / (sin(PI * x) * tgamma(1 - x));
   }
   /* gamma(x) = (x-1)(x-2)...(r) gamma(r), 1 <= r < 2 */
   r = 1;
   while (x >= 2) { x -= 1; r *= x; }
   while (x < 1) { r /= x; x += 1; }
   return r * gamma12(x);
}

double lgamma(double x)
{
   if (x != x) return x;
   if (__fpclassify(x) == FP_INFINITE) return HUGE_VAL;
   if (x <= 0 && floor(x) == x) { errno = ERANGE; return HUGE_VAL; }
   if (x == 1 || x == 2) return 0;
   if (x < 0.5)
   {
      double s = sin(PI * x);
      return log(PI / fabs(s)) - lgamma(1 - x);
   }
   if (x < 30) return log(tgamma(x));
   return lgamma_pos(x);
}
