#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <stddef.h>
int main(void)
{
   char b[64]; int n; long long x = 0; unsigned long long y = 0; int64_t z = INT64_MIN; char hc = 0; short hs = 0; double d; float f = 0;
   printf("%lld %llu %llx %llX %llo\n", -1234567890123LL, ULLONG_MAX, 0xdeadbeefcafeULL, 255ULL, 8ULL);
   printf("[%20lld] [%-20lld] [%+lld] [%020lld] [%.25lld]\n", LLONG_MAX, LLONG_MIN, 5LL, -42LL, 7LL);
   printf("%" PRId64 " %" PRIu32 " %" PRIx16 " %jd %zu %td\n", z, UINT32_MAX, (uint16_t)0xabcd, (intmax_t)-9, sizeof(int), (ptrdiff_t)-3);
   printf("%hhd %hhu %hd %hu\n", 300, 300, -5, 65535u);
   printf("%a %A %.3a %a %a %a %.0a %#a\n", 1.0, 255.5, 3.14159, 0.0, -0.1, 1e-310, 1.5, 2.0);
   n = snprintf(b, 10, "hello %s", "world, long"); printf("%d [%s]\n", n, b);
   n = snprintf(NULL, 0, "%d", 12345); printf("%d\n", n);
   printf("%d %lld %llu %g %d %d\n", n, x, y, (double)f, hc, hs);
   { lldiv_t q = lldiv(-100LL, 7LL); printf("%lld %lld\n", q.quot, q.rem); }
   { bool t = true; printf("%d %d\n", t, (bool)0.1); }
   printf("%ls %lc\n", L"wide", (int)'W');
   return 0;
}
