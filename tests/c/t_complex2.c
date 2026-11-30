#include <stdio.h>
#include <complex.h>
double complex g1 = 1.5 - 2.5 * I;
float complex g2 = 3;
struct { int a; double complex z; } gs = { 1, 2 * I };
int main(void) { static double complex sz = (1 + I) * (1 - I); printf("%g %g %g %g %g %g %g\n", __real__ g1, __imag__ g1, __real__ g2, __imag__ g2, __imag__ gs.z, __real__ sz, __imag__ sz); return 0; }
