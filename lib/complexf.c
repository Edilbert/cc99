/* float and long double versions of the complex functions */
#include <complex.h>
#undef creal
#undef cimag
#undef crealf
#undef cimagf
#undef creall
#undef cimagl

float _Complex cacosf(float _Complex z) { return cacos(z); }
long double _Complex cacosl(long double _Complex z) { return cacos(z); }
float _Complex casinf(float _Complex z) { return casin(z); }
long double _Complex casinl(long double _Complex z) { return casin(z); }
float _Complex catanf(float _Complex z) { return catan(z); }
long double _Complex catanl(long double _Complex z) { return catan(z); }
float _Complex ccosf(float _Complex z) { return ccos(z); }
long double _Complex ccosl(long double _Complex z) { return ccos(z); }
float _Complex csinf(float _Complex z) { return csin(z); }
long double _Complex csinl(long double _Complex z) { return csin(z); }
float _Complex ctanf(float _Complex z) { return ctan(z); }
long double _Complex ctanl(long double _Complex z) { return ctan(z); }
float _Complex cacoshf(float _Complex z) { return cacosh(z); }
long double _Complex cacoshl(long double _Complex z) { return cacosh(z); }
float _Complex casinhf(float _Complex z) { return casinh(z); }
long double _Complex casinhl(long double _Complex z) { return casinh(z); }
float _Complex catanhf(float _Complex z) { return catanh(z); }
long double _Complex catanhl(long double _Complex z) { return catanh(z); }
float _Complex ccoshf(float _Complex z) { return ccosh(z); }
long double _Complex ccoshl(long double _Complex z) { return ccosh(z); }
float _Complex csinhf(float _Complex z) { return csinh(z); }
long double _Complex csinhl(long double _Complex z) { return csinh(z); }
float _Complex ctanhf(float _Complex z) { return ctanh(z); }
long double _Complex ctanhl(long double _Complex z) { return ctanh(z); }
float _Complex cexpf(float _Complex z) { return cexp(z); }
long double _Complex cexpl(long double _Complex z) { return cexp(z); }
float _Complex clogf(float _Complex z) { return clog(z); }
long double _Complex clogl(long double _Complex z) { return clog(z); }
float _Complex csqrtf(float _Complex z) { return csqrt(z); }
long double _Complex csqrtl(long double _Complex z) { return csqrt(z); }
float _Complex conjf(float _Complex z) { return conj(z); }
long double _Complex conjl(long double _Complex z) { return conj(z); }
float _Complex cprojf(float _Complex z) { return cproj(z); }
long double _Complex cprojl(long double _Complex z) { return cproj(z); }
float cabsf(float _Complex z) { return (float)cabs(z); }
long double cabsl(long double _Complex z) { return cabs(z); }
float cargf(float _Complex z) { return (float)carg(z); }
long double cargl(long double _Complex z) { return carg(z); }
float cimagf(float _Complex z) { return (float)cimag(z); }
long double cimagl(long double _Complex z) { return cimag(z); }
float crealf(float _Complex z) { return (float)creal(z); }
long double creall(long double _Complex z) { return creal(z); }
float _Complex cpowf(float _Complex x, float _Complex y) { return cpow(x, y); }
long double _Complex cpowl(long double _Complex x, long double _Complex y) { return cpow(x, y); }
