#include <stdio.h>
#include <string.h>
#include <math.h>
static void p(double d){unsigned long long u; memcpy(&u,&d,8); printf("%016llx\n", u);}
int main(void){
p(nearbyint(0.5));
p(nearbyint(1.5));
p(nearbyint(2.5));
p(nearbyint(-0.5));
p(nearbyint(-1.5));
p(nearbyint(2.4999));
p(nearbyint(-3.7));
p(nearbyint(1e+300));
p(nearbyint(4503599627370495.5));
p(nearbyint(-0.0));
p(rint(0.5));
p(rint(1.5));
p(rint(2.5));
p(rint(-0.5));
p(rint(-1.5));
p(rint(2.4999));
p(rint(-3.7));
p(rint(1e+300));
p(rint(4503599627370495.5));
p(rint(-0.0));
p(round(0.5));
p(round(1.5));
p(round(2.5));
p(round(-0.5));
p(round(-1.5));
p(round(2.4999));
p(round(-3.7));
p(round(1e+300));
p(round(4503599627370495.5));
p(round(-0.0));
p(trunc(0.5));
p(trunc(1.5));
p(trunc(2.5));
p(trunc(-0.5));
p(trunc(-1.5));
p(trunc(2.4999));
p(trunc(-3.7));
p(trunc(1e+300));
p(trunc(4503599627370495.5));
p(trunc(-0.0));
return 0;}