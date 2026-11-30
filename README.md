CC99
====

C99 compiler for the Sparrow09 (Hitachi 6309)

A cross compiler for hosts running macOS, Linux or Windows. It
generates source code for the [BS9](https://github.com/edilbert/bs9)
assembler and produces Sparrow files that are started with `LOAD` and
`RUN` on the [Sparrow09](https://codeberg.org/for/sparrow09).
CC99 is the C99 successor of CC9 (C89).

* complete C99 language: `long long` (64 bit), `_Bool`, `_Complex`,
  variable length arrays, designated initialisers, compound literals,
  `inline`, `restrict`, mixed declarations, hexadecimal floating
  constants, `__func__`, variadic macros, `_Pragma`
* `float`/`double` in IEEE 754, bit exact; `long long` arithmetic in
  assembler
* `--short`: `double` = `float` and `long long` = `long` for faster,
  smaller programs (not C99)
* complete C99 library (stdio on the console, stdlib, string, math with
  all C99 functions, complex, tgmath, stdint, inttypes, stdbool, wchar,
  wctype, fenv, time, ...)
* 55.5 KB for program and data: the ROM $8000-$FDFF is switched off at
  the start, the stack lies in the common RAM
* only the parts of the program and library that are used are linked
* test runner for the Specht simulator

```
make
./cc99 examples/hello.c        # -> examples/hello.x
./cc99 examples/c99demo.c
```

See [MANUAL.md](MANUAL.md) for the reference manual
(German: [MANUAL_de.md](MANUAL_de.md)).

License
-------

CC99 is released into the public domain ([Unlicense](LICENSE)).
