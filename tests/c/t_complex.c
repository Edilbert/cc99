#include <stdio.h>
#include <complex.h>
double complex gz;
double complex mk(double r, double i) { return r + i * I; }
void pr(const char *s, double complex z) { printf("%s %g %g\n", s, __real__ z, __imag__ z); }
int main(void)
{
   double complex a = 1.0 + 2.0 * I, b = mk(3, -4), c;
   float complex f = 2.0f - 1.0f * I;
   pr("a", a); pr("b", b);
   pr("a+b", a + b); pr("a-b", a - b); pr("a*b", a * b); pr("a/b", a / b);
   pr("-a", -a); pr("a*2", a * 2); pr("1/a", 1 / a); pr("f*a", f * a);
   c = a; c += b; c *= I; pr("c", c);
   printf("%d %d %d\n", a == a, a == b, a != b);
   if (a) puts("a true"); c = 0; if (!c) puts("c zero");
   printf("%g %d\n", (double)b, (int)b);
   gz = a * a; pr("gz", gz);
   f = a; pr("f", f);
   printf("%u %u\n", (unsigned)sizeof(f), (unsigned)sizeof(a));
   __real__ c = 5; __imag__ c = 6; pr("c", c);
   return 0;
}
