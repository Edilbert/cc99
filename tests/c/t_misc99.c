#include <stdio.h>
#include <stdint.h>
#if 0xFFFFFFFFFFFFFFFF != 18446744073709551615u || -1 > 0
#error pp arithmetic
#endif
#if INT64_MAX != 9223372036854775807
#error int64
#endif
#define EMPTY
#define F(a, b) [a|b]
#define S(...) #__VA_ARGS__
inline int twice(int x) { return 2 * x; }
extern inline int thrice(int x) { return 3 * x; }
int äbc = 5;
void vf(int n, int a[*]);
void vf(int n, int a[n]) { printf("vf %d\n", a[n - 1]); }
struct fl { int n; double d[]; };
int main(void)
{
   printf("%ld %d %d\n", __STDC_VERSION__, __STDC_HOSTED__, __STDC__);
   printf("%s %s\n", S(), S(a, b , c));
   printf("%d %d %d\n", twice(4), thrice(3), äbc);
   { int a[3] = { 1, 2, 3 }; vf(3, a); }
   printf("%d %d\n", -7 / 2, -7 % 2);
   printf("%u\n", (unsigned)sizeof(struct fl));
   for (int i = 0, j = 10; i < j; i += 4, j--) printf("%d,%d ", i, j);
   puts("");
   _Pragma("STDC FP_CONTRACT ON")
#pragma STDC CX_LIMITED_RANGE OFF
   printf("%s\n", __func__);
   return 0;
}
