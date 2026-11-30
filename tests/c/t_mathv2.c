#include <stdio.h>
#include <string.h>
#include <math.h>
static void p(double d){unsigned long long u; memcpy(&u,&d,8); printf("%016llx\n", u);}
int main(void){
p(erf(0.0));
p(erf(1e-10));
p(erf(-0.3));
p(erf(0.5));
p(erf(1));
p(erf(-2.7));
p(erf(10.5));
p(erf(100));
p(erf(1e-05));
p(erf(3.3));
p(erf(0.75));
p(erfc(0.0));
p(erfc(1e-10));
p(erfc(-0.3));
p(erfc(0.5));
p(erfc(1));
p(erfc(-2.7));
p(erfc(10.5));
p(erfc(100));
p(erfc(1e-05));
p(erfc(3.3));
p(erfc(0.75));
p(lgamma(0.5));
p(lgamma(1));
p(lgamma(1.5));
p(lgamma(2.5));
p(lgamma(5));
p(lgamma(10.3));
p(lgamma(20));
p(lgamma(0.1));
p(lgamma(-0.5));
p(lgamma(-2.5));
p(lgamma(30));
p(lgamma(100.7));
p(lgamma(3));
p(tgamma(0.5));
p(tgamma(1));
p(tgamma(1.5));
p(tgamma(2.5));
p(tgamma(5));
p(tgamma(10.3));
p(tgamma(20));
p(tgamma(0.1));
p(tgamma(-0.5));
p(tgamma(-2.5));
p(tgamma(30));
p(tgamma(100.7));
p(tgamma(3));
return 0;}