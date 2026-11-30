/* long double (= double) versions of the math functions */
#include <math.h>

long double acosl(long double x) { return (long double)acos(x); }
long double asinl(long double x) { return (long double)asin(x); }
long double atanl(long double x) { return (long double)atan(x); }
long double atan2l(long double x, long double y) { return (long double)atan2(x, y); }
long double cosl(long double x) { return (long double)cos(x); }
long double sinl(long double x) { return (long double)sin(x); }
long double tanl(long double x) { return (long double)tan(x); }
long double acoshl(long double x) { return (long double)acosh(x); }
long double asinhl(long double x) { return (long double)asinh(x); }
long double atanhl(long double x) { return (long double)atanh(x); }
long double coshl(long double x) { return (long double)cosh(x); }
long double sinhl(long double x) { return (long double)sinh(x); }
long double tanhl(long double x) { return (long double)tanh(x); }
long double expl(long double x) { return (long double)exp(x); }
long double exp2l(long double x) { return (long double)exp2(x); }
long double expm1l(long double x) { return (long double)expm1(x); }
long double frexpl(long double x, int * y) { return (long double)frexp(x, y); }
int ilogbl(long double x) { return ilogb(x); }
long double ldexpl(long double x, int y) { return (long double)ldexp(x, y); }
long double logl(long double x) { return (long double)log(x); }
long double log10l(long double x) { return (long double)log10(x); }
long double log1pl(long double x) { return (long double)log1p(x); }
long double log2l(long double x) { return (long double)log2(x); }
long double logbl(long double x) { return (long double)logb(x); }
long double modfl(long double x, long double * y)
{
   double t_; long double r_ = (long double)modf(x, &t_);
   *y = (long double)t_; return r_;
}
long double scalbnl(long double x, int y) { return (long double)scalbn(x, y); }
long double scalblnl(long double x, long y) { return (long double)scalbln(x, y); }
long double cbrtl(long double x) { return (long double)cbrt(x); }
long double fabsl(long double x) { return (long double)fabs(x); }
long double hypotl(long double x, long double y) { return (long double)hypot(x, y); }
long double powl(long double x, long double y) { return (long double)pow(x, y); }
long double sqrtl(long double x) { return (long double)sqrt(x); }
long double erfl(long double x) { return (long double)erf(x); }
long double erfcl(long double x) { return (long double)erfc(x); }
long double lgammal(long double x) { return (long double)lgamma(x); }
long double tgammal(long double x) { return (long double)tgamma(x); }
long double ceill(long double x) { return (long double)ceil(x); }
long double floorl(long double x) { return (long double)floor(x); }
long double nearbyintl(long double x) { return (long double)nearbyint(x); }
long double rintl(long double x) { return (long double)rint(x); }
long lrintl(long double x) { return lrint(x); }
long long llrintl(long double x) { return llrint(x); }
long double roundl(long double x) { return (long double)round(x); }
long lroundl(long double x) { return lround(x); }
long long llroundl(long double x) { return llround(x); }
long double truncl(long double x) { return (long double)trunc(x); }
long double fmodl(long double x, long double y) { return (long double)fmod(x, y); }
long double remainderl(long double x, long double y) { return (long double)remainder(x, y); }
long double remquol(long double x, long double y, int * z) { return (long double)remquo(x, y, z); }
long double copysignl(long double x, long double y) { return (long double)copysign(x, y); }
long double nanl(const char * x) { return (long double)nan(x); }
long double nextafterl(long double x, long double y) { return (long double)nextafter(x, y); }
long double nexttowardl(long double x, long double y) { return (long double)nexttoward(x, y); }
long double fdiml(long double x, long double y) { return (long double)fdim(x, y); }
long double fmaxl(long double x, long double y) { return (long double)fmax(x, y); }
long double fminl(long double x, long double y) { return (long double)fmin(x, y); }
long double fmal(long double x, long double y, long double z) { return (long double)fma(x, y, z); }
