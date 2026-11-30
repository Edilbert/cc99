#include <stdio.h>
typedef long long ll;
typedef unsigned long long ull;
static void pu(ull v) { char b[24]; int i = 0; do { b[i++] = '0' + (int)(v % 10); v /= 10; } while (v); while (i) putchar(b[--i]); }
static void ps(ll v) { if (v < 0) { putchar('-'); pu(-(ull)v); } else pu(v); }
static void px(ull v) { int i; for (i = 60; i >= 0; i -= 4) putchar("0123456789abcdef"[(int)(v >> i) & 15]); }
ll g = 123456789012345LL;
ull gu = 0xFEDCBA9876543210ULL;
ll add(ll a, ll b) { return a + b; }
struct S { char c; ll x; int y; };
int main(void)
{
   ll a = -987654321987LL, b = 1234567LL, c;
   ull u = 18446744073709551615ULL;
   struct S s;
   int i; long l = -5;
   ps(a); putchar('\n');
   ps(a + b); putchar(' '); ps(a - b); putchar(' '); ps(a * b); putchar(' ');
   ps(a / b); putchar(' '); ps(a % b); putchar('\n');
   pu(u); putchar(' '); px(gu); putchar(' '); px(gu >> 4); putchar(' '); px(gu << 12); putchar('\n');
   px((ull)(a >> 3)); putchar(' '); px(a & 0xFFFF00FF); putchar(' '); px(a | 7); putchar(' '); px(a ^ g); putchar(' '); px(~a); putchar('\n');
   ps(add(g, l)); putchar(' '); c = l; ps(c); putchar(' '); c = (unsigned)40000; ps(c); putchar(' '); i = (int)g; printf("%d %ld\n", i, (long)g);
   printf("%d %d %d %d %d %d\n", a < b, a > b, a == a, gu > u, gu < u, (ll)-1 < 0);
   s.c = 1; s.x = g * 3; s.y = 7; ps(s.x); putchar('\n');
   c = 1; for (i = 0; i < 62; i++) c *= 2; ps(c); putchar(' '); ps(c / 3); putchar(' '); pu(u / 7); putchar(' '); pu(u % 1000); putchar('\n');
   { double d = (double)g; ps((ll)d); putchar(' '); d = -1e18; ps((ll)d); putchar(' '); pu((ull)1.8e19); putchar(' '); printf("%g %g\n", (double)u, (double)a); }
   switch (g) { case 123456789012345LL: puts("sw ok"); break; default: puts("sw bad"); }
   { ll t = 5; t += 10; t <<= 3; t--; ++t; t %= 7; ps(t); putchar('\n'); }
   if (a) puts("nz"); if (!(a - a)) puts("z");
   for (i = 0; i < 70; i += 9) { px(gu >> i); putchar(' '); px((ll)gu >> i); putchar('\n'); }
   return 0;
}
