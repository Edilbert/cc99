#include <stdio.h>
_Bool gb = 5;
struct B { _Bool f:1; _Bool g; };
int sum(int n, int a[n][n]) { int s = 0, i, j; for (i = 0; i < n; i++) for (j = 0; j < n; j++) s += a[i][j]; return s; }
int f(int n)
{
   int a[n], i, t = 0;
   double d[n + 1];
   for (i = 0; i < n; i++) { a[i] = i * i; d[i] = i / 2.0; }
   for (i = 0; i < n; i++) t += a[i];
   printf("n=%d sizeof a=%u d=%u t=%d d=%g\n", n, (unsigned)sizeof a, (unsigned)sizeof d, t, d[n-1]);
   {
      int m[n][n + 1];
      int (*p)[n + 1] = m;
      for (i = 0; i < n; i++) { int j; for (j = 0; j <= n; j++) m[i][j] = i * 10 + j; }
      printf("m=%d %d %u %u\n", m[n-1][n], p[1][2], (unsigned)sizeof m, (unsigned)sizeof *p);
   }
   return t;
}
int main(void)
{
   _Bool b = 0, c;
   struct B s;
   int i, k;
   double z = 0.0;
   long long q = 1LL << 40;
   char *pp = "x";
   c = 256; printf("%d %d %d\n", b, c, gb);
   b = z; c = 0.5; printf("%d %d\n", b, c);
   b = q; c = pp; printf("%d %d %d\n", b, c, (_Bool)(q >> 41));
   s.f = 2; s.g = -1; printf("%d %d %d\n", s.f, s.g, sizeof(_Bool));
   b = 1; b++; printf("%d ", b); b--; printf("%d ", b); b--; printf("%d\n", b);
   for (i = 1; i < 6; i++) f(i);
   for (k = 0; k < 300; k++) { int v[k + 1]; v[k] = k; if (k == 299) printf("loop %d\n", v[k]); if (k % 2) continue; }
   {
      int n = 3, a[3][3] = {{1,2,3},{4,5,6},{7,8,9}};
      printf("sum %d\n", sum(n, a));
   }
   return 0;
}
