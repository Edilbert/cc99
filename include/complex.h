#ifndef _COMPLEX_H
#define _COMPLEX_H
#define complex _Complex
#define _Complex_I (1.0fi)
#define I _Complex_I
#define __CPROTO(name, ret) \
   ret name(double _Complex z); \
   float name##f(float _Complex z); \
   long double name##l(long double _Complex z);
#define __CFUNC(name) \
   double _Complex name(double _Complex z); \
   float _Complex name##f(float _Complex z); \
   long double _Complex name##l(long double _Complex z);
__CFUNC(cacos) __CFUNC(casin) __CFUNC(catan) __CFUNC(ccos) __CFUNC(csin) __CFUNC(ctan)
__CFUNC(cacosh) __CFUNC(casinh) __CFUNC(catanh) __CFUNC(ccosh) __CFUNC(csinh) __CFUNC(ctanh)
__CFUNC(cexp) __CFUNC(clog) __CFUNC(csqrt) __CFUNC(conj) __CFUNC(cproj)
double cabs(double _Complex z);
float cabsf(float _Complex z);
long double cabsl(long double _Complex z);
double carg(double _Complex z);
float cargf(float _Complex z);
long double cargl(long double _Complex z);
double cimag(double _Complex z);
float cimagf(float _Complex z);
long double cimagl(long double _Complex z);
double creal(double _Complex z);
float crealf(float _Complex z);
long double creall(long double _Complex z);
double _Complex cpow(double _Complex x, double _Complex y);
float _Complex cpowf(float _Complex x, float _Complex y);
long double _Complex cpowl(long double _Complex x, long double _Complex y);
#undef __CFUNC
#undef __CPROTO
/* fast versions of the trivial functions */
#define creal(z)  ((double)__real__ (z))
#define cimag(z)  ((double)__imag__ (z))
#define crealf(z) ((float)__real__ (z))
#define cimagf(z) ((float)__imag__ (z))
#define creall(z) ((long double)__real__ (z))
#define cimagl(z) ((long double)__imag__ (z))
#endif
