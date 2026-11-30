#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <limits.h>
int main(void)
{
   double x = 3.14159265;
   long long ll = 123456789;
   printf("%f %g %e %.3f %a\n", x, x, x, 2.5, 1.0);
   printf("%lld %llx %ld\n", ll, ll, (long)LLONG_MAX);
   printf("%g %g\n", strtod("1.25e3", NULL), atof("0.1"));
   printf("%g %g %g %g\n", sqrt(2.0), sin(1.0), exp(1.0), log(10.0));
   printf("%d %g %g\n", DBL_DIG, DBL_MAX, DBL_EPSILON);
   { double d; sscanf("2.75", "%lf", &d); printf("%g\n", d); }
   return 0;
}
