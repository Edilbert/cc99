#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void p(const char *s) { double d = strtod(s, 0); unsigned long u; memcpy(&u, &d, 4); printf("%s %08lx\n", s, u); }
int main(void)
{
   p("1e-45"); p("1.4e-45"); p("7e-46"); p("7.1e-46"); p("1.1754942e-38"); p("1.17549435e-38");
   p("3.4028235e38"); p("3.40282357e38"); p("3.5e38"); p("123456789012345678901234567890"); p("0.000000000000000000000000000000000000000000001");
   p("16777217"); p("16777219"); p("0.1"); p("1e10"); p("1e-10"); p("2.5e-39");
   return 0;
}
