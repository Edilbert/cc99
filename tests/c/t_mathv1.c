#include <stdio.h>
#include <string.h>
#include <math.h>
static void p(double d){unsigned long long u; memcpy(&u,&d,8); printf("%016llx\n", u);}
int main(void){
p(log1p(0.0));
p(log1p(1e-10));
p(log1p(-0.3));
p(log1p(0.5));
p(log1p(1));
p(log1p(-2.7));
p(log1p(10.5));
p(log1p(100));
p(log1p(1e-05));
p(log1p(3.3));
p(log1p(0.75));
p(log2(0.0));
p(log2(1e-10));
p(log2(-0.3));
p(log2(0.5));
p(log2(1));
p(log2(-2.7));
p(log2(10.5));
p(log2(100));
p(log2(1e-05));
p(log2(3.3));
p(log2(0.75));
p(logb(0.0));
p(logb(1e-10));
p(logb(-0.3));
p(logb(0.5));
p(logb(1));
p(logb(-2.7));
p(logb(10.5));
p(logb(100));
p(logb(1e-05));
p(logb(3.3));
p(logb(0.75));
p(cbrt(0.0));
p(cbrt(1e-10));
p(cbrt(-0.3));
p(cbrt(0.5));
p(cbrt(1));
p(cbrt(-2.7));
p(cbrt(10.5));
p(cbrt(100));
p(cbrt(1e-05));
p(cbrt(3.3));
p(cbrt(0.75));
return 0;}