#include <stdio.h>
#include <string.h>
#include <math.h>
static void p(double d){unsigned long long u; memcpy(&u,&d,8); printf("%016llx\n", u);}
int main(void){
p(acosh(1));
p(acosh(1.5));
p(acosh(2));
p(acosh(10));
p(acosh(10000000000.0));
p(acosh(1.0000001));
p(acosh(3.7));
p(asinh(0.0));
p(asinh(1e-10));
p(asinh(-0.3));
p(asinh(0.5));
p(asinh(1));
p(asinh(-2.7));
p(asinh(10.5));
p(asinh(100));
p(asinh(1e-05));
p(asinh(3.3));
p(asinh(0.75));
p(atanh(0));
p(atanh(0.1));
p(atanh(-0.5));
p(atanh(0.9));
p(atanh(0.999));
p(atanh(-1e-09));
p(atanh(0.3));
p(exp2(0.0));
p(exp2(1e-10));
p(exp2(-0.3));
p(exp2(0.5));
p(exp2(1));
p(exp2(-2.7));
p(exp2(10.5));
p(exp2(100));
p(exp2(1e-05));
p(exp2(3.3));
p(exp2(0.75));
p(expm1(0.0));
p(expm1(1e-10));
p(expm1(-0.3));
p(expm1(0.5));
p(expm1(1));
p(expm1(-2.7));
p(expm1(10.5));
p(expm1(100));
p(expm1(1e-05));
p(expm1(3.3));
p(expm1(0.75));
return 0;}