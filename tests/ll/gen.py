#!/usr/bin/env python3
# random long long test vectors: gen.py seed count -> C program on stdout,
# expected output with --expect
import random, sys, struct
seed, n = int(sys.argv[1]), int(sys.argv[2])
expect = len(sys.argv) > 3
r = random.Random(seed)
M = (1 << 64) - 1
def s64(x): x &= M; return x - (1 << 64) if x >> 63 else x
def rnd():
    k = r.choice([1, 2, 4, 8, 15, 16, 24, 31, 32, 33, 40, 48, 56, 63, 64])
    v = r.getrandbits(k)
    if r.random() < 0.5: v = -v
    return v & M
def tdiv(a, b):
    q = abs(a) // abs(b)
    return -q if (a < 0) != (b < 0) else q
prog, out = [], []
for i in range(n):
    a, b = rnd(), rnd()
    sa, sb = s64(a), s64(b)
    sh = r.randrange(64)
    res = [(a + b) & M, (a - b) & M, (a * b) & M, a & b, a | b, a ^ b,
           (a << sh) & M, a >> sh, (sa >> sh) & M]
    if b:
        res += [a // b, a % b]
        if not (sa == -(1 << 63) and sb == -1):
            q = tdiv(sa, sb); res += [q & M, (sa - q * sb) & M]
        else: res += [a, 0]
    else: res += [0, 0, 0, 0]
    res += [int(sa < sb), int(a < b), int(sa == sb)]
    d = float(sa); du = float(a)
    res += [struct.unpack('>Q', struct.pack('>d', d))[0], struct.unpack('>Q', struct.pack('>d', du))[0]]
    e = r.randrange(-5, 63)
    dd = r.uniform(1, 2) * 2.0 ** e * r.choice([1, -1])
    res += [int(dd) & M, int(abs(dd)) & M if abs(dd) < 2.0**64 else 0]
    out.append(' '.join('%016x' % v for v in res))
    prog.append('T(0x%016xULL,0x%016xULL,%d,%r);' % (a, b, sh, dd))
if expect:
    print('\n'.join(out))
else:
    print(r'''#include <stdio.h>
#include <string.h>
typedef unsigned long long U; typedef long long S;
static void px(U v) { int i; for (i = 60; i >= 0; i -= 4) putchar("0123456789abcdef"[(int)(v >> i) & 15]); putchar(' '); }
static void pd(double d) { U u; memcpy(&u, &d, 8); px(u); }
static void T(U a, U b, int sh, double dd)
{
   S sa = (S)a, sb = (S)b;
   px(a + b); px(a - b); px(a * b); px(a & b); px(a | b); px(a ^ b);
   px(a << sh); px(a >> sh); px((U)(sa >> sh));
   if (b) { px(a / b); px(a % b);
      if (!(sa == (S)0x8000000000000000ULL && sb == -1)) { px((U)(sa / sb)); px((U)(sa % sb)); } else { px(a); px(0); } }
   else { px(0); px(0); px(0); px(0); }
   px(sa < sb); px(a < b); px(sa == sb);
   pd((double)sa); pd((double)a);
   px((U)(S)dd); px((U)(dd < 0 ? -dd : dd));
   putchar('\n');
}
int main(void) {''')
    for p in prog: print('   ' + p)
    print('   return 0;\n}')
