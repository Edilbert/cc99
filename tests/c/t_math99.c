#include <stdio.h>
#include <math.h>
#include <float.h>
static const float sinf_ = INFINITY;
static const double nn = NAN;
int main(void)
{
   float fs = 1e-40f; double x = 1e-310;
   printf("%d %d %d %d %d\n", fpclassify(0.0), fpclassify(1.0), fpclassify(x), fpclassify(fs), fpclassify(INFINITY));
   printf("%d %d %d %d %d %d\n", isnan(NAN), isnan(nn), isinf(sinf_), isfinite(1.0), isnormal(fs), signbit(-0.0));
   printf("%d %d %d %d\n", isgreater(NAN, 1.0), isless(1.0, 2.0), isunordered(NAN, 1.0), islessgreater(1.0, 1.0));
   printf("%g %g %g %g %g\n", NAN, -INFINITY, HUGE_VALF, fmax(NAN, 3.0), copysign(2.0, -0.0));
   printf("%d %g %g %g\n", ilogb(1024.0), logb(0.1), nextafter(1.0, 2.0) - 1.0, scalbn(1.0, -1074));
   printf("%g %g %g %g %g %g\n", round(2.5), round(-2.5), rint(2.5), rint(3.5), trunc(-2.7), nearbyint(-0.5));
   printf("%g %g %ld %lld\n", remainder(5.0, 2.0), remainder(7.0, 2.0), lround(-2.5), llrint(1e15 + 0.5));
   { int q; double r = remquo(10.0, 3.0, &q); printf("%g %d\n", r, q); }
   printf("%.17g %.17g\n", fma(0.1, 10.0, -1.0), fdim(3.0, 5.0));
   printf("%g %g %g\n", sinf(1.0f), expf(1.0f), (double)powl(2.0L, 0.5L));
   printf("%d %d\n", FLT_EVAL_METHOD, DECIMAL_DIG);
   return 0;
}
