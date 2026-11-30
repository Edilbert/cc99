#include <stdio.h>
#include <stdlib.h>
int main(void)
{
   long long x; unsigned long long y; double d, e; float f; signed char hc; short hs; int n, k;
   n = sscanf("-9223372036854775808 18446744073709551615 0x1Fp4 inf nan(x) 12 34", "%lld %llu %lf %f %lf %hhd %hd%n", &x, &y, &d, &f, &e, &hc, &hs, &k);
   printf("%d %lld %llu %g %g %g %d %d %d\n", n, x, y, d, (double)f, e, hc, hs, k);
   n = sscanf("0x1.8p1 -INFINITY 1e5x", "%la %lf %lf", &d, &e, &x); printf("%d %g %g\n", n, d, e);
   printf("%g %g %g\n", strtod("0x1p-1074", NULL), strtod("0X.8", NULL), strtod("0x123456789abcdefp0", NULL));
   printf("%lld %lld %llu %lld\n", strtoll("-0x7fffffffffffffff", NULL, 0), atoll("  123456789012"), strtoull("777", NULL, 8), llabs(-77LL));
   { lldiv_t q = lldiv(-100LL, 7LL); printf("%lld %lld\n", q.quot, q.rem); }
   return 0;
}
