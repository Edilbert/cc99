#include <stdio.h>
int main(void)
{
   printf("%a %A\n", 1.0, 255.5);
   printf("%a %A %.3a %a %a %a %.0a %#a\n", 1.0, 255.5, 3.14159, 0.0, -0.1, 1e-310, 1.5, 2.0);
   return 0;
}
