/*
 * math library: double precision, or single precision with cc99 --short
 * (the polynomial kernels follow fdlibm for double; for float they are
 *  fitted to |error| <= 1 ulp)
 */
#include <math.h>
#include <errno.h>
#include <float.h>

#ifndef __CC99_SHORT__

typedef union { double d; struct { unsigned long hi, lo; } w; } dbits;

const union __huge_u __huge_val_u = { { 0x7FF00000UL, 0UL } };

static double make_inf(void)
{
   dbits u;
   u.w.hi = 0x7FF00000UL;
   u.w.lo = 0;
   return u.d;
}

static double make_nan(void)
{
   dbits u;
   u.w.hi = 0x7FF80000UL;
   u.w.lo = 0;
   return u.d;
}

static int is_inf(double x)
{
   dbits u;
   u.d = x;
   return (u.w.hi & 0x7FFFFFFFUL) == 0x7FF00000UL && u.w.lo == 0;
}

double fabs(double x)
{
   dbits u;
   u.d = x;
   u.w.hi &= 0x7FFFFFFFUL;
   return u.d;
}

double frexp(double value, int *exp)
{
   dbits u;
   int e;
   u.d = value;
   e = (int)((u.w.hi >> 20) & 0x7FF);
   if (e == 0)
   {
      if ((u.w.hi & 0x7FFFFFFFUL) == 0 && u.w.lo == 0) { *exp = 0; return value; }
      /* subnormal */
      u.d = value * 18014398509481984.0;   /* 2^54 */
      e = (int)((u.w.hi >> 20) & 0x7FF) - 54;
   }
   else if (e == 0x7FF) { *exp = 0; return value; }
   *exp = e - 1022;
   u.w.hi = (u.w.hi & 0x800FFFFFUL) | 0x3FE00000UL;
   return u.d;
}

double ldexp(double x, int exp)
{
   dbits u;
   int e;
   if (x == 0 || x != x || is_inf(x)) return x;
   u.d = x;
   e = (int)((u.w.hi >> 20) & 0x7FF);
   if (e == 0)
   {
      u.d = x * 18014398509481984.0;
      e = (int)((u.w.hi >> 20) & 0x7FF) - 54;
   }
   if (exp > 5000) exp = 5000;
   if (exp < -5000) exp = -5000;
   e += exp;
   if (e >= 0x7FF)
   {
      errno = ERANGE;
      return (u.w.hi & 0x80000000UL) ? -make_inf() : make_inf();
   }
   if (e <= 0)
   {
      /* result is subnormal or zero: scale in two steps */
      if (e < -54) { errno = ERANGE; return (u.w.hi & 0x80000000UL) ? -0.0 : 0.0; }
      u.w.hi = (u.w.hi & 0x800FFFFFUL) | ((unsigned long)(e + 54) << 20);
      return u.d / 18014398509481984.0;
   }
   u.w.hi = (u.w.hi & 0x800FFFFFUL) | ((unsigned long)e << 20);
   return u.d;
}

/* round towards zero */
static double trunc_(double x)
{
   dbits u;
   int e;
   u.d = x;
   e = (int)((u.w.hi >> 20) & 0x7FF) - 1023;
   if (e >= 52) return x;
   if (e < 0) { u.w.hi &= 0x80000000UL; u.w.lo = 0; return u.d; }
   if (e >= 20)
   {
      int n = 52 - e;    /* bits to clear in lo: 0..32 */
      if (n >= 32) u.w.lo = 0;
      else u.w.lo &= ~((1UL << n) - 1);
   }
   else
   {
      u.w.lo = 0;
      u.w.hi &= ~((1UL << (20 - e)) - 1);
   }
   return u.d;
}

#define EXP_MAX   709.782712893384
#define EXP_MIN   (-745.2)
#define SQRT_STEPS 3
#define LN2_HI  6.93147180369123816490e-01
#define LN2_LO  1.90821492927058770002e-10
/* pi/2 in three parts (33 + 33 + 53 bits) */
#define PIO2_1  1.5707963267341256e+00
#define PIO2_2  6.0771005065061922e-11
#define PIO2_3  2.0222662487959506e-21

/* sin(x) for |x| <= pi/4 */
static double sin_poly(double x)
{
   double z = x * x;
   double r = 8.33333333332248946124e-03 + z * (-1.98412698298579493134e-04 +
              z * (2.75573137070700676789e-06 + z * (-2.50507602534068634195e-08 +
              z * 1.58969099521155010221e-10)));
   return x + x * z * (-1.66666666666666324348e-01 + z * r);
}

/* cos(x) for |x| <= pi/4 */
static double cos_poly(double x)
{
   double z = x * x;
   double r = z * (4.16666666666666019037e-02 + z * (-1.38888888888741095749e-03 +
              z * (2.48015872894767294178e-05 + z * (-2.75573143513906633035e-07 +
              z * (2.08757232129817482790e-09 + z * -1.13596475577881948265e-11)))));
   return 1 - (0.5 * z - z * r);
}

/* e^r for |r| <= ln2/2 */
static double exp_poly(double r)
{
   double t = r * r;
   double c = r - t * (1.66666666666666019037e-01 + t * (-2.77777777770155933842e-03 +
              t * (6.61375632143793436117e-05 + t * (-1.65339022054652515390e-06 +
              t * 4.13813679705723846039e-08))));
   return 1 + (r + r * c / (2 - c));
}

/* log(1+f) for 1+f in [sqrt(2)/2, sqrt(2)] */
static double log_poly(double f)
{
   double s = f / (2 + f), z = s * s, w = z * z, hfsq = 0.5 * f * f;
   double t1 = w * (3.999999999940941908e-01 + w * (2.222219843214978396e-01 +
               w * 1.531383769920937332e-01));
   double t2 = z * (6.666666666666735130e-01 + w * (2.857142874366239149e-01 +
               w * (1.818357216161805012e-01 + w * 1.479819860511658591e-01)));
   return f - (hfsq - s * (hfsq + t1 + t2));
}

/* atan(x) for |x| <= 7/16 */
static double atan_poly(double x)
{
   double z = x * x, w = z * z;
   double s1 = z * (3.33333333333329318027e-01 + w * (1.42857142725034663711e-01 +
               w * (9.09088713343650656196e-02 + w * (6.66107313738753120669e-02 +
               w * (4.97687799461593236017e-02 + w * 1.62858201153657823623e-02)))));
   double s2 = w * (-1.99999999998764832476e-01 + w * (-1.11111104054623557880e-01 +
               w * (-7.69187620504482999495e-02 + w * (-5.83357013379057348645e-02 +
               w * -3.65315727442169155270e-02))));
   return x - x * (s1 + s2);
}

#else  /* --short: double is IEEE single precision */

typedef union { double d; unsigned long b; } fbits;
static double bits_f(unsigned long b) { fbits u; u.b = b; return u.d; }
static unsigned long f_bits(double d) { fbits u; u.d = d; return u.b; }

static double make_inf(void) { return bits_f(0x7F800000UL); }
static double make_nan(void) { return bits_f(0x7FC00000UL); }
static int is_inf(double x) { return (f_bits(x) & 0x7FFFFFFFUL) == 0x7F800000UL; }
double fabs(double x) { return bits_f(f_bits(x) & 0x7FFFFFFFUL); }

double frexp(double value, int *exp)
{
   unsigned long u = f_bits(value);
   int e = (int)((u >> 23) & 0xFF);
   if (e == 0)
   {
      if ((u & 0x7FFFFFFFUL) == 0) { *exp = 0; return value; }
      u = f_bits(value * 33554432.0);       /* 2^25 */
      e = (int)((u >> 23) & 0xFF) - 25;
   }
   else if (e == 0xFF) { *exp = 0; return value; }
   *exp = e - 126;
   return bits_f((u & 0x807FFFFFUL) | 0x3F000000UL);
}

double ldexp(double x, int exp)
{
   unsigned long u;
   int e;
   if (x == 0 || x != x || is_inf(x)) return x;
   u = f_bits(x);
   e = (int)((u >> 23) & 0xFF);
   if (e == 0)
   {
      u = f_bits(x * 33554432.0);
      e = (int)((u >> 23) & 0xFF) - 25;
   }
   if (exp > 1000) exp = 1000;
   if (exp < -1000) exp = -1000;
   e += exp;
   if (e >= 0xFF)
   {
      errno = ERANGE;
      return (u & 0x80000000UL) ? -make_inf() : make_inf();
   }
   if (e <= 0)
   {
      if (e < -25) { errno = ERANGE; return (u & 0x80000000UL) ? -0.0 : 0.0; }
      return bits_f((u & 0x807FFFFFUL) | ((unsigned long)(e + 25) << 23)) / 33554432.0;
   }
   return bits_f((u & 0x807FFFFFUL) | ((unsigned long)e << 23));
}

static double trunc_(double x)
{
   unsigned long u = f_bits(x);
   int e = (int)((u >> 23) & 0xFF) - 127;
   if (e >= 23) return x;
   if (e < 0) return bits_f(u & 0x80000000UL);
   return bits_f(u & ~((1UL << (23 - e)) - 1));
}

#define EXP_MAX   88.7228
#define EXP_MIN   (-103.98)
#define SQRT_STEPS 2
#define LN2_HI  6.9313812256e-01
#define LN2_LO  9.0580006145e-06
/* pi/2 in three parts (12 + 12 + 24 bits) */
#define PIO2_1  1.57080078125
#define PIO2_2  -4.410743713378906e-06
#define PIO2_3  -4.371138828673793e-08

static double sin_poly(double x)
{
   double z = x * x;
   return x + x * z * (-0.166666641831398 + z * (0.008332748897373676 + z * -0.00019587950373534113));
}

static double cos_poly(double x)
{
   double z = x * x;
   return 1 - (0.5 * z - z * z * (0.0416666641831398 + z * (-0.001388830365613103 +
                                                             z * 2.4547991415602155e-05)));
}

static double exp_poly(double r)
{
   return 1 + (r + r * r * (0.5 + r * (0.16666576266288757 + r * (0.041666463017463684 +
                            r * (0.008363199420273304 + r * 0.0013933673035353422)))));
}

static double log_poly(double f)
{
   double s = f / (2 + f), z = s * s, w = z * z, hfsq = 0.5 * f * f;
   double t1 = w * (0.40000972152 + w * 0.24279078841);
   double t2 = z * (0.66666662693 + w * 0.28498786688);
   return f - (hfsq - s * (hfsq + t1 + t2));
}

static double atan_poly(double x)
{
   double z = x * x, w = z * z;
   double s1 = z * (3.3333328366e-01 + w * (1.4253635705e-01 + w * 6.1687607318e-02));
   double s2 = w * (-1.9999158382e-01 + w * -1.0648017377e-01);
   return x - x * (s1 + s2);
}

#endif

static int is_nan(double x) { return x != x; }

#define PI      3.14159265358979323846
#define PI_2    1.57079632679489661923
#define PI_4    0.78539816339744830962
#define TWO_PI  0.63661977236758134308   /* 2/pi */
#define LN2     0.69314718055994530942
#define LOG2E   1.44269504088896340736
#define LOG10E  0.43429448190325182765

double modf(double value, double *iptr)
{
   double t;
   if (is_inf(value)) { *iptr = value; return value < 0 ? -0.0 : 0.0; }
   t = trunc_(value);
   *iptr = t;
   return value - t;
}

double floor(double x)
{
   double t;
   if (is_nan(x) || is_inf(x)) return x;
   t = trunc_(x);
   if (t > x) t -= 1;
   return t;
}

double ceil(double x)
{
   double t;
   if (is_nan(x) || is_inf(x)) return x;
   t = trunc_(x);
   if (t < x) t += 1;
   return t;
}

double fmod(double x, double y)
{
   double ax, ay, r;
   int ex, ey;
   if (y == 0 || is_nan(x) || is_nan(y) || is_inf(x)) { errno = EDOM; return make_nan(); }
   if (is_inf(y)) return x;
   ax = fabs(x);
   ay = fabs(y);
   r = ax;
   while (r >= ay)
   {
      double t;
      frexp(r, &ex);
      frexp(ay, &ey);
      t = ldexp(ay, ex - ey);
      if (t > r) t = ldexp(ay, ex - ey - 1);
      r -= t;
   }
   return x < 0 ? -r : r;
}

double sqrt(double x)
{
   double y, m;
   int e, i;
   if (x < 0) { errno = EDOM; return make_nan(); }
   if (x == 0 || is_nan(x) || is_inf(x)) return x;
   m = frexp(x, &e);          /* x = m * 2^e, m in [0.5,1) */
   if (e & 1) { m *= 0.5; e++; }  /* m in [0.25,1), e even */
   y = 0.27336834 + m * (1.0045862 - m * 0.2821873);   /* error < 1.4% */
   for (i = 0; i < SQRT_STEPS; i++) y = 0.5 * (y + m / y);
   y = ldexp(y, e / 2);
   /* final correction */
   {
      double r = y * y - x;
      if (r != 0) y -= r / (2 * y);
   }
   return y;
}

double exp(double x)
{
   double k, r;
   if (is_nan(x)) return x;
   if (x > EXP_MAX) { errno = ERANGE; return make_inf(); }
   if (x < EXP_MIN) { errno = ERANGE; return 0; }
   k = floor(x * LOG2E + 0.5);
   r = (x - k * LN2_HI) - k * LN2_LO;      /* |r| <= ln2/2 */
   return ldexp(exp_poly(r), (int)k);
}

double log(double x)
{
   double m;
   int e;
   if (is_nan(x)) return x;
   if (x < 0) { errno = EDOM; return make_nan(); }
   if (x == 0) { errno = ERANGE; return -make_inf(); }
   if (is_inf(x)) return x;
   m = frexp(x, &e);
   if (m < 0.70710678118654752440) { m *= 2; e--; }
   return e * LN2_HI + (log_poly(m - 1) + e * LN2_LO);
}

double log10(double x)
{
   return log(x) * LOG10E;
}

static double ipow(double x, long n)
{
   double r = 1;
   int neg = n < 0;
   if (neg) n = -n;
   while (n)
   {
      if (n & 1) r *= x;
      x *= x;
      n >>= 1;
   }
   return neg ? 1 / r : r;
}

double pow(double x, double y)
{
   double yi;
   if (y == 0) return 1;
   if (is_nan(x) || is_nan(y)) return make_nan();
   yi = floor(y);
   if (x == 0)
   {
      if (y > 0) return 0;
      errno = EDOM;
      return make_inf();
   }
   if (yi == y && fabs(y) <= 1024) return ipow(x, (long)y);
   if (x < 0)
   {
      errno = EDOM;
      return make_nan();
   }
   return exp(y * log(x));
}

/* reduce x to [-pi/4, pi/4], returns quadrant */
static double reduce(double x, int *q)
{
   double k = floor(x * TWO_PI + 0.5);
   if (fabs(k) < 1e9) *q = (int)((long)k & 3);
   else
   {
      *q = (int)fmod(k, 4.0);
      if (*q < 0) *q += 4;
   }
   return ((x - k * PIO2_1) - k * PIO2_2) - k * PIO2_3;
}

double sin(double x)
{
   int q;
   double r;
   if (is_nan(x) || is_inf(x)) { if (is_inf(x)) errno = EDOM; return make_nan(); }
   r = reduce(x, &q);
   switch (q)
   {
      case 0: return sin_poly(r);
      case 1: return cos_poly(r);
      case 2: return -sin_poly(r);
      default: return -cos_poly(r);
   }
}

double cos(double x)
{
   int q;
   double r;
   if (is_nan(x) || is_inf(x)) { if (is_inf(x)) errno = EDOM; return make_nan(); }
   r = reduce(x, &q);
   switch (q)
   {
      case 0: return cos_poly(r);
      case 1: return -sin_poly(r);
      case 2: return -cos_poly(r);
      default: return sin_poly(r);
   }
}

double tan(double x)
{
   int q;
   double r, s, c;
   if (is_nan(x) || is_inf(x)) { if (is_inf(x)) errno = EDOM; return make_nan(); }
   r = reduce(x, &q);
   s = sin_poly(r);
   c = cos_poly(r);
   if (q & 1) return -c / s;
   return s / c;
}

double atan(double x)
{
   int neg = x < 0, inv = 0;
   double r;
   if (is_nan(x)) return x;
   if (neg) x = -x;
   if (x > 1) { x = 1 / x; inv = 1; }
   if (x > 0.41421356237309504880) r = PI_4 + atan_poly((x - 1) / (x + 1));
   else r = atan_poly(x);
   if (inv) r = PI_2 - r;
   return neg ? -r : r;
}

double atan2(double y, double x)
{
   double r;
   if (is_nan(x) || is_nan(y)) return make_nan();
   if (x == 0)
   {
      if (y > 0) return PI_2;
      if (y < 0) return -PI_2;
      return 0;
   }
   r = atan(y / x);
   if (x < 0) r += (y < 0) ? -PI : PI;
   return r;
}

double asin(double x)
{
   if (x > 1 || x < -1) { errno = EDOM; return make_nan(); }
   if (x == 1) return PI_2;
   if (x == -1) return -PI_2;
   return atan(x / sqrt((1 - x) * (1 + x)));
}

double acos(double x)
{
   if (x > 1 || x < -1) { errno = EDOM; return make_nan(); }
   if (x == -1) return PI;
   return 2 * atan(sqrt((1 - x) / (1 + x)));
}

double sinh(double x)
{
   double e;
   if (fabs(x) < 0.5)
   {
      /* Taylor series up to x^15 */
      double z = x * x;
      return x + x * z * (1.0 / 6 + z * (1.0 / 120 + z * (1.0 / 5040 + z * (1.0 / 362880 +
             z * (1.0 / 39916800 + z * (1.0 / 6227020800.0 + z * (1.0 / 1307674368000.0)))))));
   }
   e = exp(fabs(x));
   e = 0.5 * (e - 1 / e);
   return x < 0 ? -e : e;
}

double cosh(double x)
{
   double e = exp(fabs(x));
   return 0.5 * (e + 1 / e);
}

double tanh(double x)
{
   double e;
   if (fabs(x) > 20) return x < 0 ? -1.0 : 1.0;
   if (fabs(x) < 0.5) return sinh(x) / cosh(x);
   e = exp(2 * fabs(x));
   e = (e - 1) / (e + 1);
   return x < 0 ? -e : e;
}
