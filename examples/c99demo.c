/* C99 features on the Sparrow09 */
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <complex.h>

struct point { int x, y; };

static uint64_t fib(int n)
{
   uint64_t a = 0, b = 1;
   for (int i = 0; i < n; i++)
   {
      uint64_t t = a + b;
      a = b;
      b = t;
   }
   return a;
}

static int sum(int n, int m[n][n])
{
   int s = 0;
   for (int i = 0; i < n; i++) s += m[i][i];
   return s;
}

int main(void)
{
   struct point p = { .y = 2, .x = 1 };
   int sq[] = { [4] = 16, [2] = 4 };
   bool ok = true;
   double complex z = 1.0 + 2.0 * I;
   int n = 4;
   int m[n][n];

   printf("fib(90) = %" PRIu64 "\n", fib(90));
   printf("p = (%d, %d), sq[4] = %d, ok = %d\n", p.x, p.y, sq[4], ok);
   z = z * z;
   printf("(1+2i)^2 = %g%+gi\n", creal(z), cimag(z));
   for (int i = 0; i < n; i++)
      for (int j = 0; j < n; j++) m[i][j] = i * j;
   printf("trace = %d, sizeof m = %u\n", sum(n, m), (unsigned)sizeof m);
   printf("%s: %a\n", __func__, 0.1);
   return 0;
}
