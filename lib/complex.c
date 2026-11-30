/* complex arithmetic support (C99 <complex.h>) */
#include <complex.h>
#include <math.h>

#undef creal
#undef cimag
#undef crealf
#undef cimagf
#undef creall
#undef cimagl

typedef double _Complex dc;

static dc mkc(double re, double im)
{
   dc z;
   __real__ z = re;
   __imag__ z = im;
   return z;
}

/* complex division (Smith's algorithm), used by the compiler */
dc __cdivd(dc a, dc b)
{
   double ar = __real__ a, ai = __imag__ a, br = __real__ b, bi = __imag__ b;
   double r, d;
   if (fabs(br) >= fabs(bi))
   {
      if (br == 0 && bi == 0) return mkc(ar / br, ai / br);
      r = bi / br;
      d = br + bi * r;
      return mkc((ar + ai * r) / d, (ai - ar * r) / d);
   }
   r = br / bi;
   d = bi + br * r;
   return mkc((ar * r + ai) / d, (ai * r - ar) / d);
}

double creal(dc z) { return __real__ z; }
double cimag(dc z) { return __imag__ z; }
double cabs(dc z) { return hypot(__real__ z, __imag__ z); }
double carg(dc z) { return atan2(__imag__ z, __real__ z); }
dc conj(dc z) { return mkc(__real__ z, -__imag__ z); }

dc cproj(dc z)
{
   if (isinf(__real__ z) || isinf(__imag__ z)) return mkc(INFINITY, copysign(0.0, __imag__ z));
   return z;
}

dc cexp(dc z)
{
   double e = exp(__real__ z), y = __imag__ z;
   if (y == 0) return mkc(e, y);
   return mkc(e * cos(y), e * sin(y));
}

dc clog(dc z) { return mkc(log(cabs(z)), carg(z)); }

dc csqrt(dc z)
{
   double x = __real__ z, y = __imag__ z, t;
   if (x == 0 && y == 0) return mkc(0.0, y);
   if (isinf(y)) return mkc(INFINITY, y);
   t = sqrt((fabs(x) + cabs(z)) / 2);
   if (x >= 0) return mkc(t, y / (2 * t));
   return mkc(fabs(y) / (2 * t), copysign(t, y));
}

dc cpow(dc x, dc y)
{
   if (__real__ x == 0 && __imag__ x == 0)
   {
      if (__real__ y > 0 && __imag__ y == 0) return mkc(0.0, 0.0);
   }
   return cexp(y * clog(x));
}

dc csin(dc z)
{
   double x = __real__ z, y = __imag__ z;
   return mkc(sin(x) * cosh(y), cos(x) * sinh(y));
}

dc ccos(dc z)
{
   double x = __real__ z, y = __imag__ z;
   return mkc(cos(x) * cosh(y), -sin(x) * sinh(y));
}

dc ctan(dc z)
{
   double x2 = 2 * __real__ z, y2 = 2 * __imag__ z, d;
   if (fabs(y2) > 700) return mkc(0.0, y2 > 0 ? 1.0 : -1.0);
   d = cos(x2) + cosh(y2);
   return mkc(sin(x2) / d, sinh(y2) / d);
}

dc csinh(dc z)
{
   double x = __real__ z, y = __imag__ z;
   return mkc(sinh(x) * cos(y), cosh(x) * sin(y));
}

dc ccosh(dc z)
{
   double x = __real__ z, y = __imag__ z;
   return mkc(cosh(x) * cos(y), sinh(x) * sin(y));
}

dc ctanh(dc z)
{
   double x2 = 2 * __real__ z, y2 = 2 * __imag__ z, d;
   if (fabs(x2) > 700) return mkc(x2 > 0 ? 1.0 : -1.0, 0.0);
   d = cosh(x2) + cos(y2);
   return mkc(sinh(x2) / d, sin(y2) / d);
}

dc casinh(dc z) { return clog(z + csqrt(z * z + 1)); }
dc casin(dc z)
{
   /* -i asinh(i z) */
   dc w = casinh(mkc(-__imag__ z, __real__ z));
   return mkc(__imag__ w, -__real__ w);
}
dc cacos(dc z)
{
   dc w = casin(z);
   return mkc(1.57079632679489661923 - __real__ w, -__imag__ w);
}
dc catanh(dc z) { return 0.5 * (clog(1 + z) - clog(1 - z)); }
dc catan(dc z)
{
   /* -i atanh(i z) */
   dc w = catanh(mkc(-__imag__ z, __real__ z));
   return mkc(__imag__ w, -__real__ w);
}
dc cacosh(dc z)
{
   dc w = clog(z + csqrt(z + 1) * csqrt(z - 1));
   return w;
}
