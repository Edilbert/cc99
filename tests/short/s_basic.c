#include <stdio.h>
#include <string.h>
static void px(double d) { unsigned long u; memcpy(&u, &d, 4); printf("%08lx\n", u); }
double g = 2.5;
int main(void)
{
   double a = 1.5, b = 0.1, c;
   long l = -123456;
   printf("%u %u %u\n", (unsigned)sizeof(double), (unsigned)sizeof(long long), (unsigned)sizeof(long double));
   px(a + b); px(a - b); px(a * b); px(a / b); px(-a); px(g * 3);
   c = l; px(c); l = (long)(a * 1000.7); printf("%ld %d %d %d\n", l, a < b, a > b, a == 1.5);
   px(1e30 * 1e10); px(1e-30 * 1e-15); px(0.0 / 0.0 == 0.0 / 0.0);
   if (b) puts("true");
   { int i = 7; c = i; px(c / 2); i = c * 3; printf("%d\n", i); }
   return 0;
}
