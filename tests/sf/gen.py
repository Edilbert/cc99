#!/usr/bin/env python3
# random single precision test vectors for cc99 --short
#   gen.py seed count      -> C program
#   gen.py seed count x    -> expected output
import struct, random, math, sys
import numpy as np
seed, n = int(sys.argv[1]), int(sys.argv[2])
expect = len(sys.argv) > 3
r = random.Random(seed)
def f(b): return np.frombuffer(struct.pack('>I', b), dtype='>f4')[0].astype(np.float32)
def b(x):
    x = np.float32(x)
    if np.isnan(x): return 0x7FC00000
    return struct.unpack('>I', struct.pack('>f', x))[0]
def rnd(mode):
    if mode == 0: return r.getrandbits(32)
    if mode == 1: return (r.getrandbits(1) << 31) | ((127 + r.randint(-20, 20)) << 23) | r.getrandbits(23)
    if mode == 2: return (r.getrandbits(1) << 31) | (r.choice([r.randint(0, 25), r.randint(230, 254)]) << 23) | r.getrandbits(23)
    return b(r.choice([0.0, -0.0, 1.0, -1.0, 0.5, 3.0, 3e38, -3e38, 1e-45, 1.1754944e-38, math.inf, -math.inf, 1.5, 0.1, 2.0**31, -2.0**31, 4294967295.0, 16777217.0]))
rows, prog = [], []
for i in range(n):
    m = i % 4
    a, c = rnd(m), rnd(m)
    if m == 1 and i % 3 == 0:
        c = b(f(a) * np.float32(1 + r.choice([1, -1]) * 2.0 ** -r.randint(1, 24)))
    A, C = f(a), f(c)
    with np.errstate(all='ignore'):
        res = [b(A + C), b(A - C), b(A * C), b(A / C)]
    cmp = 2 if (np.isnan(A) or np.isnan(C)) else (-1 if A < C else (1 if A > C else 0))
    t = math.trunc(float(A)) if np.isfinite(A) else None
    lv = t if (t is not None and -2**31 <= t < 2**31) else None
    li = r.getrandbits(32) - 2**31
    ui = r.getrandbits(32)
    rows.append('%08x %08x %08x %08x %d %s %08x %08x' % (res[0], res[1], res[2], res[3], cmp,
                 str(lv) if lv is not None else '-', b(np.float32(li)), b(np.float32(ui))))
    prog.append('T(0x%08xUL,0x%08xUL,%dL,0x%08xUL);' % (a, c, li, ui))
if expect:
    print('\n'.join(rows))
else:
    print(r'''#include <stdio.h>
#include <string.h>
static unsigned long fb(float x) { unsigned long u; memcpy(&u, &x, 4); return u; }
static float bf(unsigned long u) { float x; memcpy(&x, &u, 4); return x; }
static void T(unsigned long ua, unsigned long uc, long li, unsigned long ui)
{
   float a = bf(ua), c = bf(uc);
   unsigned long r[4];
   int k;
   r[0] = fb(a + c); r[1] = fb(a - c); r[2] = fb(a * c); r[3] = fb(a / c);
   for (k = 0; k < 4; k++)
      if ((r[k] & 0x7F800000UL) == 0x7F800000UL && (r[k] & 0x7FFFFFUL)) r[k] = 0x7FC00000UL;
   printf("%08lx %08lx %08lx %08lx %d ", r[0], r[1], r[2], r[3],
          a != a || c != c ? 2 : a < c ? -1 : a > c ? 1 : 0);
   if (a == a && a >= -2147483648.0f && a < 2147483648.0f) printf("%ld ", (long)a); else printf("- ");
   printf("%08lx %08lx\n", fb((float)li), fb((float)ui));
}
int main(void) {''')
    for p in prog: print('   ' + p)
    print('   return 0;\n}')
