#include <stdio.h>
#include <time.h>
int main(void)
{
   struct tm t = { 5, 4, 15, 1, 0, 105, 6, 0, 0 };   /* Sat 2005-01-01 15:04:05 */
   char b[200];
   int i;
   strftime(b, sizeof b, "%C|%D|%e|%F|%g|%G|%h|%r|%R|%T|%u|%V|%Ey|%Od", &t); puts(b);
   for (i = 0; i < 4; i++)
   {
      struct tm u = t;
      u.tm_year = 108 + i; u.tm_mon = 11; u.tm_mday = 29 + i; u.tm_yday = 362 + i; u.tm_wday = (1 + i * 2) % 7;
      mktime(&u);
      strftime(b, sizeof b, "%F %a %G-W%V-%u", &u); puts(b);
   }
   return 0;
}
