#include <stdio.h>
#include <wchar.h>
#include <wctype.h>
#include <tgmath.h>
#include <fenv.h>
#include <iso646.h>
int main(void)
{
   wchar_t buf[40], *p;
   wchar_t *w = L"Hello, wide world";
   float f = 2.0f; double d = 2.0; long double ld = 2.0L; double complex z = 4.0;
   printf("%u %d %d\n", (unsigned)wcslen(w), wcscmp(w, L"Hello"), iswupper(w[0]));
   wcscpy(buf, w); wcscat(buf, L"!"); p = wcschr(buf, L'w');
   wprintf(L"%ls|%ls|%d|%s\n", buf, p, 42, "narrow");
   swprintf(buf, 40, L"x=%d y=%.2f", 7, 1.5); wprintf(L"%ls\n", buf);
   printf("%ld %u\n", wcstol(L"  -123abc", &p, 10), (unsigned)wcslen(p));
   printf("%d %d %d\n", sizeof(sqrt(f)), sizeof(sqrt(d)), sizeof(sqrt(z)));
   printf("%g %g %g %g\n", (double)sqrt(f), sqrt(d), (double)sqrt(ld), creal(sqrt(z)));
   printf("%g %g\n", pow(2, 10), (double)pow(2.0f, 3.0f));
   feraiseexcept(FE_OVERFLOW); printf("%d %d %d\n", fetestexcept(FE_OVERFLOW) != 0, fetestexcept(FE_INVALID), fegetround() == FE_TONEAREST);
   printf("%d\n", 1 and not 0);
   return 0;
}
