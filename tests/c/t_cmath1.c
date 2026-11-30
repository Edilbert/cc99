#include <stdio.h>
#include <complex.h>
#include <math.h>
static void pr(const char *s, double complex z) { printf("%s %.6f %.6f\n", s, creal(z), cimag(z)); }
int main(void)
{
   double complex z = 0.5 + 0.7 * I, w = -1.2 + 0.3 * I;
   pr("exp", cexp(z)); pr("log", clog(w)); pr("sqrt", csqrt(w)); pr("pow", cpow(z, w));
   pr("sin", csin(z)); pr("cos", ccos(z)); pr("tan", ctan(z)); pr("asin", casin(z)); pr("acos", cacos(z)); pr("atan", catan(z));
   return 0;
   pr("sinh", csinh(z)); pr("cosh", ccosh(z)); pr("tanh", ctanh(z)); pr("asinh", casinh(z)); pr("acosh", cacosh(w)); pr("atanh", catanh(z));
   printf("%.6f %.6f\n", cabs(w), carg(w)); pr("conj", conj(z)); pr("proj", cproj(z));
   { float complex f = 1.0f + 2.0f * I; f = csqrtf(f); printf("%.5f %.5f\n", crealf(f), cimagf(f)); }
   return 0;
}
