/* float and long double versions of the math functions */
#include <math.h>

float acosf(float x) { return (float)acos(x); }
float asinf(float x) { return (float)asin(x); }
float atanf(float x) { return (float)atan(x); }
float atan2f(float x, float y) { return (float)atan2(x, y); }
float cosf(float x) { return (float)cos(x); }
float sinf(float x) { return (float)sin(x); }
float tanf(float x) { return (float)tan(x); }
float acoshf(float x) { return (float)acosh(x); }
float asinhf(float x) { return (float)asinh(x); }
float atanhf(float x) { return (float)atanh(x); }
float coshf(float x) { return (float)cosh(x); }
float sinhf(float x) { return (float)sinh(x); }
float tanhf(float x) { return (float)tanh(x); }
float expf(float x) { return (float)exp(x); }
float exp2f(float x) { return (float)exp2(x); }
float expm1f(float x) { return (float)expm1(x); }
float frexpf(float x, int * y) { return (float)frexp(x, y); }
int ilogbf(float x) { return ilogb(x); }
float ldexpf(float x, int y) { return (float)ldexp(x, y); }
float logf(float x) { return (float)log(x); }
float log10f(float x) { return (float)log10(x); }
float log1pf(float x) { return (float)log1p(x); }
float log2f(float x) { return (float)log2(x); }
float logbf(float x) { return (float)logb(x); }
float modff(float x, float * y)
{
   double t_; float r_ = (float)modf(x, &t_);
   *y = (float)t_; return r_;
}
float scalbnf(float x, int y) { return (float)scalbn(x, y); }
float scalblnf(float x, long y) { return (float)scalbln(x, y); }
float cbrtf(float x) { return (float)cbrt(x); }
float fabsf(float x) { return (float)fabs(x); }
float hypotf(float x, float y) { return (float)hypot(x, y); }
float powf(float x, float y) { return (float)pow(x, y); }
float sqrtf(float x) { return (float)sqrt(x); }
float erff(float x) { return (float)erf(x); }
float erfcf(float x) { return (float)erfc(x); }
float lgammaf(float x) { return (float)lgamma(x); }
float tgammaf(float x) { return (float)tgamma(x); }
float ceilf(float x) { return (float)ceil(x); }
float floorf(float x) { return (float)floor(x); }
float nearbyintf(float x) { return (float)nearbyint(x); }
float rintf(float x) { return (float)rint(x); }
long lrintf(float x) { return lrint(x); }
long long llrintf(float x) { return llrint(x); }
float roundf(float x) { return (float)round(x); }
long lroundf(float x) { return lround(x); }
long long llroundf(float x) { return llround(x); }
float truncf(float x) { return (float)trunc(x); }
float fmodf(float x, float y) { return (float)fmod(x, y); }
float remainderf(float x, float y) { return (float)remainder(x, y); }
float remquof(float x, float y, int * z) { return (float)remquo(x, y, z); }
float copysignf(float x, float y) { return (float)copysign(x, y); }
float nanf(const char * x) { return (float)nan(x); }
float nextafterf(float x, float y) { return (float)nextafter(x, y); }
float nexttowardf(float x, long double y) { return (float)nexttoward(x, y); }
float fdimf(float x, float y) { return (float)fdim(x, y); }
float fmaxf(float x, float y) { return (float)fmax(x, y); }
float fminf(float x, float y) { return (float)fmin(x, y); }
float fmaf(float x, float y, float z) { return (float)fma(x, y, z); }
