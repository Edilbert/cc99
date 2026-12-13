#!/bin/sh
# cc99 regression tests: compile with cc99, run in Specht (spechtrun),
# compare the output with the expected output.
# Needs the Sparrow09 v6 ROM (sparrow.rom/sparrow.sym from software/ROM).
# tests/c, fp, ll and the c-testsuite run with --double.
#
# Environment:
#   CC99          cc99 executable           (default: ../cc99)
#   SPECHTRUN    spechtrun executable     (default: ../tools/spechtrun/spechtrun)
#   SPARROW_ROM  sparrow.rom              (default: ./sparrow.rom)
#   SPARROW_SYM  sparrow.sym              (default: ./sparrow.sym)
#   CTS          c-testsuite checkout     (optional, runs the C89 and C99 tests)
cd "$(dirname "$0")"
CC99=${CC99:-../cc99}
RUN=${SPECHTRUN:-../tools/spechtrun/spechtrun}
ROM=${SPARROW_ROM:-sparrow.rom}
SYM=${SPARROW_SYM:-sparrow.sym}
T=$(mktemp -d)
pass=0; fail=0

run() {  # file.x [input]
   if [ -n "$2" ]; then
      $RUN -r $ROM -y $SYM -n 3000000000 "$1" < "$2"
   else
      $RUN -r $ROM -y $SYM -n 3000000000 "$1" < /dev/null
   fi
}

for t in c/*.c; do
   n=$(basename $t .c)
   in=""; [ -f c/$n.in ] && in=c/$n.in
   if $CC99 -w --double -o $T/$n.x $t && run $T/$n.x $in > $T/$n.out 2>&1 && cmp -s $T/$n.out c/$n.expected; then
      pass=$((pass+1))
   else
      fail=$((fail+1)); echo "FAIL $n"
   fi
done

# default mode (double = float via the ROM library, long long = long)
for t in short/*.c; do
   n=$(basename $t .c)
   if $CC99 -w -o $T/$n.x $t && run $T/$n.x > $T/$n.out 2>&1 && cmp -s $T/$n.out short/$n.expected; then
      pass=$((pass+1))
   else
      fail=$((fail+1)); echo "FAIL short $n"
   fi
done

# default mode: random single precision test vectors (needs python3 + numpy)
if python3 -c "import numpy" 2>/dev/null; then
   for seed in 1 2 3; do
      python3 sf/gen.py $seed 150 > $T/f$seed.c
      python3 sf/gen.py $seed 150 x > $T/f$seed.exp
      if $CC99 -w -o $T/f$seed.x $T/f$seed.c && run $T/f$seed.x | cmp -s - $T/f$seed.exp; then
         pass=$((pass+1))
      else
         fail=$((fail+1)); echo "FAIL single precision vectors seed $seed"
      fi
   done
fi

# --double: random IEEE test vectors (needs python3 + numpy)
if python3 -c "import numpy" 2>/dev/null; then
   for seed in 1 2 3 4 5; do
      python3 fp/gen.py $seed 100 > $T/v$seed.c
      if $CC99 -w --double -o $T/v$seed.x $T/v$seed.c && run $T/v$seed.x | grep -q "bad=0"; then
         pass=$((pass+1))
      else
         fail=$((fail+1)); echo "FAIL float vectors seed $seed"
      fi
   done
fi

# long long: random test vectors (needs python3)
if python3 -c "import random" 2>/dev/null; then
   for seed in 1 2 3; do
      python3 ll/gen.py $seed 40 > $T/l$seed.c
      python3 ll/gen.py $seed 40 x > $T/l$seed.exp
      if $CC99 -w --double -o $T/l$seed.x $T/l$seed.c && run $T/l$seed.x | sed 's/ $//' | cmp -s - $T/l$seed.exp; then
         pass=$((pass+1))
      else
         fail=$((fail+1)); echo "FAIL long long vectors seed $seed"
      fi
   done
fi

if [ -n "$CTS" ]; then
   for t in $CTS/tests/single-exec/*.c; do
      grep -qw c11 $t.tags && continue
      n=$(basename $t .c)
      if $CC99 -w --double -o $T/cts$n.x $t 2>/dev/null && run $T/cts$n.x > $T/cts$n.out 2>&1 &&
         cmp -s $T/cts$n.out $t.expected; then
         pass=$((pass+1))
      else
         echo "fail c-testsuite $n"
      fi
   done
fi

rm -rf $T
echo "passed: $pass  failed: $fail"
[ $fail -eq 0 ]
