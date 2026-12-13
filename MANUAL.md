# CC99 Reference Manual

*Deutsche Fassung: [MANUAL_de.md](MANUAL_de.md)*

CC99 is a C99 (ISO/IEC 9899:1999) compiler for the **Sparrow09**, the
6309 homebrew computer. It runs on any host with a standard C compiler
(Linux, macOS, Windows), generates source code for the **BS9**
assembler and runs BS9. The result is a Sparrow file (`.x`) that is
loaded on the Sparrow09 with `LOAD` and started with `RUN`.

---

## Contents

1. [Building and installing](#1-building-and-installing)
2. [Running the compiler](#2-running-the-compiler)
3. [Running programs on the Sparrow09](#3-running-programs-on-the-sparrow09)
4. [Memory layout](#4-memory-layout)
5. [Language](#5-language)
6. [Data types](#6-data-types)
7. [Floating point](#7-floating-point)
8. [The C library](#8-the-c-library)
9. [Calling convention and assembler](#9-calling-convention-and-assembler)
10. [Program size and optimisation](#10-program-size-and-optimisation)
11. [Testing with Specht](#11-testing-with-specht)
12. [Limits and known differences](#12-limits-and-known-differences)
13. [Structure of the compiler](#13-structure-of-the-compiler)

---

## 1. Building and installing

```
make                      # builds cc99
make install              # to /usr/local (PREFIX=... to change)
make WIN=y                # Windows executable with MinGW
```

`make install` copies `cc99` to `$PREFIX/bin`, the library to
`$PREFIX/lib/cc99/lib` and the headers to `$PREFIX/lib/cc99/include`.

CC99 looks for its files relative to its own executable:

| What | Searched in |
|------|-------------|
| library | `<cc99 dir>/lib`, then `<cc99 dir>/../lib/cc99/lib`, or `-L` |
| headers | `<library>/../include`, then `<cc99 dir>/include` |
| BS9 | `<cc99 dir>/bs9`, then `bs9` in `PATH`, or `-B` |

CC99 can be used directly in its source directory without installing.

---

## 2. Running the compiler

```
cc99 [options] file.c ...
```

All given C files and the C library are compiled together into **one**
program. There is no separate linker: CC99 translates everything into
one BS9 source file, includes only the functions and data that are
reachable from the program, and lets BS9 write the Sparrow file.

| Option | Meaning |
|--------|---------|
| `-o file` | output file (default: first source with `.x`) |
| `-S` | write BS9 source (`.as9`) only, do not assemble |
| `-E` | preprocess only, output to stdout |
| `-I path` | additional include directory |
| `-D name[=value]` | define a macro |
| `-U name` | undefine a macro |
| `-L path` | library directory |
| `-B path` | BS9 executable |
| `-funsigned-char` | plain `char` is unsigned (default: signed) |
| `-nostdlib` | compile without the C library |
| `-O0` | switch off the peephole optimiser |
| `-w` | no warnings |
| `-k` | keep `.as9`, `.ls9` and `.sym` after assembling |
| `-v` | show the BS9 command |
| `--org=ADDR` | load address (default `$2000`) |
| `--stack=ADDR` | initial stack pointer in the common RAM `$0200-$2000` (default `$1D00`, constant `DEFAULT_STACK_TOP` in `cc99.h`) |
| `--rom-on` | leave the ROM on: program, data and heap below `$8000` |
| `--double` | `double` = IEEE double (8 bytes), `long long` = 64 bit (C99, see section 7) |
| `--short` | `double` = `float`, `long long` = `long` (the default, not C99) |
| `--no-header` | no Sparrow header and no BASIC line, plain binary |
| `--version` | print the version |

Addresses may be decimal or start with `$` or `0x`.

```
cc99 hello.c                    # -> hello.x
cc99 -o game.x main.c gfx.c     # several files
cc99 -S -o test.as9 test.c      # look at the assembler output
```

Error messages show the file, the line, the source line and the
position:

```
test.c:4: error: expected ';' or ','
       return x;
       ^
```

Calls of functions that are defined nowhere are reported before
assembling (`undefined reference to 'name'`).

---

## 3. Running programs on the Sparrow09

The `.x` file has the Sparrow format: an 8 byte header (`S`, bank,
load address, length, checksum 0), followed by the BASIC line

```
2026 SYS $200F
```

and the program. On the Sparrow09:

```
LOAD "HELLO.X"
RUN
```

`RUN` executes the BASIC line, `SYS` jumps into the C program. When
`main()` returns (or `exit()` is called) the program returns to BASIC.
The BASIC registers and the BASIC stack are preserved.

With `--no-header` a plain binary without header is written; the entry
point is the load address.

---

## 4. Memory layout

CC99 needs the **Sparrow09 v6 ROM** (`software/ROM` from December 2026).
Programs use only its documented interface: the BIOS functions via
`SWI2`, the shadow bytes and CPLD registers for switching the ROM
(`software/ROM/api.as9`), the vector `K_FPCALL` (`$FFDA`) and the
address table of the IEEE 754 library in ROM bank 1 (`$8800`). They
therefore do not depend on the ROM version as long as this interface
stays the same. Older ROMs (v4) are not supported: the startup code
checks the jump tables and stops with the message `THIS PROGRAM NEEDS
THE SPARROW09 V6 ROM`.

```
$0000-$1FFF  common RAM: BIOS, BASIC, buffers
  $1300-$1CFF  C stack (grows downwards from $1D00, --stack)
  $1D00-$1FFF  BASIC (machine) stack
$1FF8        Sparrow header (8 bytes, only in the file)
$2000        BASIC line "2026 SYS $200F"
$200F        startup code (__start)
             program code
             initialised data
__eop        end of the file
             uninitialised data (cleared at start)
__end        start of the heap (malloc), grows upwards
   ...
$FAFF        end of the heap
$FB00-$FBFF  I/O
$FC00-$FFFF  common ROM (vectors, FP_Call, interrupt handling)
```

The startup code switches the ROM `$8000-$FAFF` off. A program
therefore has **54.25 KB** (`$2000-$FAFF`, 55552 bytes) for code, data
and heap; the stack lies in the common RAM (2.5 KB). The startup code

1. saves the BASIC registers and the BASIC stack pointer,
2. sets the C stack to `STACK_TOP`,
3. checks that the v6 ROM is present (jump table of bank 0 at `$800F`,
   vector `K_FPCALL`),
4. switches the ROM off as documented in `api.as9`
   (`V6_ROMEN` = 0, write to `CPLD_ROM_OFF`, interrupts masked),
5. clears the uninitialised data,
6. calls `main(0, NULL)` and then `exit()`; `exit()` switches the ROM
   on again (`V6_ROMEN` = 1, `CPLD_ROM_ON`) before it returns to BASIC.

The interrupt handler and the `SWI2` BIOS of the v6 ROM save the
memory configuration, switch the ROM on and restore the configuration
afterwards, so interrupts stay enabled and BIOS calls work while the
ROM is off. The same holds for the IEEE 754 library: `FP_Call`
switches ROM bank 1 in, calls the routine and restores the banking, so
it may be called from code anywhere in `$2000-$FAFF`.

**The stack must lie in the common RAM** (`$0200-$2000`): interrupt
handlers, BIOS calls and the floating point library run on the stack
of the program with the ROM switched on. CC99 rejects other `--stack`
values. The default `$1D00` uses the area `$1300-$1CFF`, which BIOS
and BASIC do not use (FCBs at `$1200-$12FF`, BASIC stack from `$1FFF`
downwards). The default is the constant `DEFAULT_STACK_TOP` in
`cc99.h`; the end of the memory is `MEM_TOP_ROM_OFF` (`$FB00`) and
`MEM_TOP_ROM_ON` (`$8000`).

`--rom-on` leaves the ROM on: code, data and heap share **24 KB**
(`$2000-$7FFF`). This is needed for programs that call routines in the
switchable ROM (`$8000-$FAFF`) directly with `JSR`.

**BIOS and library calls:** data passed by address to a BIOS function
(e.g. the string for `PUTS`) or to the IEEE library (`ATOF`,
`FDIGITS`) must lie below `$8000`, because the routine runs with the
ROM on; the C library copies such data to the stack. `PEEK`/`POKE` of
`$8000-$FAFF` access the RAM.

---

## 5. Language

CC99 compiles the complete C99 language. It is based on CC9, the C89
compiler for the Sparrow09, and accepts every C89 program as well.

C89:

* all data types including `float`, `double`, `long double`, `struct`,
  `union`, bit-fields, `enum`, `typedef`
* pointers, multidimensional arrays, function pointers, complex
  declarators (`int (*f(int))(int, int)`)
* structures as parameters, return values and in assignments
* initialisers for arrays, structures and unions, nested and partially
  braced, array size from the initialiser (`int a[] = ...`)
* `static` and `extern` at file and block scope, several translation
  units
* functions with a variable number of arguments (`<stdarg.h>`)
* old style (K&R) function definitions and functions without
  prototype with the default argument promotions
* `switch` on `int`, `long` and `long long` values, `goto`, all loops
* the complete preprocessor: macros with parameters, `#` and `##`,
  `#if`/`#elif` with `defined`, `#include`, `#line`, `#error`,
  `#pragma once`, trigraphs, `__FILE__`, `__LINE__`, `__DATE__`,
  `__TIME__`, `__STDC__`

C99:

* `long long` and `unsigned long long` (64 bit), constants with `LL`,
  `ULL`, 64 bit arithmetic in `#if`
* `_Bool` (with `<stdbool.h>`): every conversion to `_Bool` gives 0 or 1
* `_Complex` (`float`, `double` and `long double _Complex`), imaginary
  constants (`2.0i`, `I` from `<complex.h>`), `__real__` / `__imag__`
* variable length arrays, also multidimensional, as parameters
  (`int m[n][n]`, `int a[*]`) and in `sizeof`; the memory is released
  when the block is left (also with `break`, `continue`, `goto`)
* designated initialisers (`.member =`, `[index] =`, nested), compound
  literals (`(struct point){ 1, 2 }`), non constant initialisers for
  automatic arrays and structures
* declarations anywhere in a block and in the first clause of `for`
* `inline` functions (C99 semantics: an `inline` definition without
  `extern` is local to the translation unit), `restrict`, `static` and
  qualifiers in array parameters (`int a[static 3]`)
* flexible array members (`struct s { int n; char d[]; };`)
* hexadecimal floating constants (`0x1.8p3`)
* `__func__`, `//` comments, universal character names (`\u00e4`) and
  UTF-8 letters in identifiers, strings and wide character constants
* variadic macros (`__VA_ARGS__`), empty macro arguments, `_Pragma`
* reaching the closing `}` of `main` returns 0
* `_Static_assert` and `_Generic` from C11 are available as extensions
  (`<tgmath.h>` is implemented with `_Generic`)

### Predefined macros

| Macro | Value |
|-------|-------|
| `__STDC__` | 1 |
| `__STDC_VERSION__` | `199901L` |
| `__STDC_HOSTED__` | 1 |
| `__CC99__` | 1 |
| `__SPARROW09__`, `__6309__`, `__6809__`, `__BIG_ENDIAN__` | 1 |
| `__CHAR_UNSIGNED__` | 1, only with `-funsigned-char` |
| `__CC99_SHORT__` | 1, unless `--double` is given |

### Extensions

* `$` in identifiers
* inline assembler: `asm("...")` as a statement or at file scope (see
  [section 9](#9-calling-convention-and-assembler))
* `__attribute__((...))` and `__extension__` are ignored
* `#pragma push_macro("name")` / `#pragma pop_macro("name")`
* `_Static_assert(expr, "text")` and `_Generic` (C11)
* `__real__`, `__imag__` (GNU) also as lvalues
* calling an undeclared function: warning, declaration as `int name()`
  (as in C89; C99 requires a diagnostic)

---

## 6. Data types

The 6309 is a big endian CPU. There is no alignment: all types and
structure members may be at any address, structures have no padding.

| Type | Size | Range |
|------|------|-------|
| `char` | 1 | -128..127 (with `-funsigned-char`: 0..255) |
| `signed char` / `unsigned char` | 1 | -128..127 / 0..255 |
| `short`, `int` | 2 | -32768..32767 |
| `unsigned short`, `unsigned` | 2 | 0..65535 |
| `long` | 4 | -2147483648..2147483647 |
| `unsigned long` | 4 | 0..4294967295 |
| `long long` | 8 | -9223372036854775808..9223372036854775807 |
| `unsigned long long` | 8 | 0..18446744073709551615 |
| `_Bool` | 1 | 0, 1 |
| `float` | 4 | IEEE 754 binary32 |
| `double`, `long double` | 8 | IEEE 754 binary64 |
| `float _Complex` | 8 | two `float` (real part first) |
| `double _Complex`, `long double _Complex` | 16 | two `double` |
| pointer | 2 | |
| `enum` | 2 | like `int` |

`size_t` is `unsigned int`, `ptrdiff_t`, `wchar_t` and `wint_t` are
`int`, `intmax_t` is `long long`. `L"..."` creates an array of 16 bit
characters; UTF-8 sequences and `\u` names in wide strings and wide
character constants give the Unicode code point (up to `\uFFFF`).

A variable length array is allocated on the stack; the variable itself
holds a pointer to the data. Its size is computed when the declaration
is executed; `sizeof` of a VLA is computed at run time.

**Bit-fields** are allocated in 16 bit units, starting with the most
significant bit. A bit-field never crosses a unit (at most 16 bits); if
it does not fit into the current unit, a new one is started. `int`
bit-fields are signed. `enum` bit-fields are unsigned if the `enum` has
no negative values (as in GCC).

Integer division and remainder round towards zero; the remainder has
the sign of the dividend. `>>` on negative values shifts
arithmetically. A division by 0 raises the CPU exception (monitor).

---

## 7. Floating point

CC99 has two floating point modes. **By default** `double` is the same
as `float` (single precision) and the IEEE 754 library of the Sparrow09
ROM does the work; this mode is described at the end of this section.
With **`--double`** `double` has 8 bytes as required by C99:

`float` and `double` are IEEE 754 numbers. The basic operations,
comparisons and conversions are written in assembler (`lib/float.as9`)
and round exactly as required by IEEE 754 (round to nearest even),
including denormals, infinity and NaN. The results are bit identical to
those of a PC; this is checked with random test vectors.

Calculations are done in `double` precision, `float` is only a storage
format: results of type `float` are rounded to `float` precision on
assignment, on conversion and for `float` operations
(`FLT_EVAL_METHOD` is 0).

`long long` arithmetic is written in assembler as well
(`lib/llong.as9`): addition, subtraction and the bit operations work
in place on the stack, multiplication and division take 64 steps. The
conversions between `long long` and `double` round exactly.

Complex numbers are objects of two real numbers. The compiler breaks
complex expressions down into real operations; the division uses
Smith's algorithm (`__cdivd` in the library) to avoid overflow. The
functions of `<complex.h>` are written in C.

`<fenv.h>`: the rounding mode is always "to nearest"
(`fesetround` accepts only `FE_TONEAREST`). The arithmetic does not
set the exception flags; they can be set and tested with
`feraiseexcept`, `fetestexcept` etc.

The floating point routines use static work areas and are therefore
not reentrant: do not use floating point in interrupt routines.

The mathematical functions in `<math.h>` are written in C. `sin`,
`cos`, `tan`, `exp`, `log`, `atan` and their relatives evaluate fixed
polynomials (the kernels of fdlibm) after an argument reduction; they
were compared with exact values (mpmath) and are accurate to 1 unit in
the last place, `pow` to about 10. The C99 functions were compared with
the GNU C library: most results agree within 2 units in the last place,
`erfc`, `lgamma` and `tgamma` within about 10 (more near the zeros of
`lgamma`). The
classification macros (`fpclassify`, `isnan`, `isinf`, `signbit`, ...),
`INFINITY`, `NAN` and the comparison macros (`isless`, ...) are
available. The `f` and `l` versions of all functions exist; they
compute in `double`.

### Default: single precision from the ROM, 32 bit `long long`

By default (`--short`), `double` and `long double` are the same type
as `float` (IEEE 754 binary32, `sizeof` 4), and `long long` is the same
type as `long` (32 bit). Complex types change accordingly (`double
_Complex` has 8 bytes). This is not conforming to C99 (which requires
at least 10 decimal digits for `double` and 64 bits for `long long`),
but programs become much smaller and faster. With **`--double`** CC99
uses real 8 byte `double` and 64 bit `long long` as described above.

In the default mode the macro `__CC99_SHORT__` is defined, and the
headers follow: `DBL_DIG` is 6, `DBL_MAX` about 3.4e38, `LLONG_MAX` is
`LONG_MAX`, `int64_t` and `uint64_t` do not exist, `%lld` reads a
`long`.

* Floating point values are held in the register Q like `long` values
  (instead of 8 bytes on the stack) and passed, returned and stored as
  4 bytes. Floating point constants without suffix are `float`.
* **All floating point operations use the IEEE 754 library of the
  ROM** (ROM bank 1), called through `JSR [K_FPCALL]` and the address
  table at `$8800` (`lib/romfp.as9`): the four basic operations,
  comparisons, conversions, `sqrt`, `fmod`, `sin`, `cos`, `tan`,
  `asin`, `acos`, `atan`, `atan2`, `exp`, `log`, `log10`, `pow`,
  `sinh`, `cosh`, `tanh`, `ldexp` and `frexp`. Arithmetic, `sqrt`,
  `fmod` and the conversions are correctly rounded; the other functions
  were checked with exact values (mpmath) and were correctly rounded in
  all test cases (the ROM documentation guarantees about 1 unit in the
  last place). `errno` is set to `EDOM` for a NaN and to `ERANGE` for
  an infinite result. `floor`, `ceil`, `modf`, `fabs` and the C99
  functions are written in C.
* `printf` uses `FDIGITS` of the ROM: at most **9 significant digits**
  are correctly rounded, further digits are printed as zeros
  (`%.12e` of `0.1f` gives `1.000000000000e-01`, not
  `1.000000014901e-01`). `strtod`, `atof` and `scanf` use `ATOF` of
  the ROM (correctly rounded); hexadecimal numbers, `INF` and
  `NAN(...)` are handled in C.
* The whole program including the library is compiled in the same
  mode; object code of the two modes cannot be mixed (CC99 always
  compiles the library together with the program).

Speed (executed instructions in Specht, including the call):

| Operation | `--double` | default (ROM) |
|---|---|---|
| addition | 294 | 160 |
| multiplication | 965 | 184 |
| division | 2786 | 634 |
| `sin` | 13 700 | 2 300 |
| `exp` | 17 700 | 2 900 |
| `log` | 22 400 | 2 200 |
| `sqrt` | 19 900 | 1 900 |

`examples/mandel.c` needs 90 million instructions with `--double` and
38 million in the default mode. Since the library is in the ROM, a
program with `printf("%g")` and a multiplication needs 6.9 KB (10.6 KB
with `--double`), a program with `atof`, `sin`, `sqrt`, `exp` and
`printf` 9.8 KB (17.8 KB with the single precision library of CC99 1.0).

---

## 8. The C library

All C99 headers are available: `assert.h`, `complex.h`, `ctype.h`,
`errno.h`, `fenv.h`, `float.h`, `inttypes.h`, `iso646.h`, `limits.h`,
`locale.h`, `math.h`, `setjmp.h`, `signal.h`, `stdarg.h`, `stdbool.h`,
`stddef.h`, `stdint.h`, `stdio.h`, `stdlib.h`, `string.h`, `tgmath.h`,
`time.h`, `wchar.h`, `wctype.h`. `sparrow.h` adds Sparrow09 specific
functions.

### Input and output

* `stdout` and `stderr` write to the console with the BIOS function
  `PUTC` (screen or serial port, depending on the switches). The BIOS
  outputs `'\n'` as a new line.
* `stdin` reads line by line with `GETC`. The input is echoed;
  backspace (`$08` or `$7F`) deletes the last character; RETURN passes
  the line to the program. **Ctrl-D** at the start of a line is end of
  file (`EOF`). `__stdin_echo = 0` (from `<sparrow.h>`) switches off
  the echo.
* `printf`, `fprintf`, `sprintf`, `snprintf`, `vprintf`, `vsnprintf`
  etc. support all C99 conversions: `%d %i %u %o %x %X %c %s %p %n %%
  %e %E %f %F %g %G %a %A` with flags, width, precision, `*` and the
  length modifiers `hh h l ll j z t L`; `%ls` and `%lc` print wide
  characters.
* `scanf`, `fscanf`, `sscanf`, `vscanf`, `vfscanf`, `vsscanf` with
  `%d %i %u %o %x %c %s %[ %a %e %f %g %n %p`, `*`, width and the same
  length modifiers; floating point input accepts hexadecimal numbers,
  `inf`, `infinity`, `nan` and `nan(...)`, as `strtod` does.
* Floating point output in `printf` and input in `scanf` is linked only
  if the program uses floating point anywhere, the `long long`
  conversions only if the program uses `long long`, and `%a` only if a
  string of the program contains `%a`. A program with `printf` has
  about 4 KB without floating point and about 10.5 KB with it.
* `<wchar.h>` works in the "C" locale: a multibyte character is one
  byte. The wide string and conversion functions, `fgetwc`/`fputwc` and
  the `wprintf`/`wscanf` families are available (`%ls` in `wscanf` is
  not supported).
* There is no file system yet: `fopen()` returns `NULL` with
  `errno = ENOENT`, `remove()` and `rename()` fail.

### Memory

`malloc`, `calloc`, `realloc` and `free` manage the area between the
end of the program (`__end`) and `$FAFF` (with `--rom-on` `$7FFF`).

### Time

`clock()` returns the 50 Hz counter of the BIOS (`CLOCKS_PER_SEC` =
50). The Sparrow09 has no calendar time for C programs yet: `time()`
returns `(time_t)-1`. `gmtime`, `localtime`, `mktime`, `asctime`,
`ctime`, `strftime` and `difftime` are available and count from 1970.

### Other

* `exit()` calls the functions registered with `atexit()` and returns
  to BASIC; the exit status is in register D. `_Exit()` returns
  without calling them.
* `<stdlib.h>`: `strtoll`, `strtoull`, `atoll`, `llabs`, `lldiv`,
  `strtof`, `strtold`; `<inttypes.h>`: `imaxabs`, `imaxdiv`,
  `strtoimax`, `strtoumax` and the `PRI...`/`SCN...` macros.
* `strftime` knows all C99 conversions including `%F %T %G %g %V %u`;
  the `E` and `O` modifiers are ignored.
* `abort()` raises `SIGABRT`. `signal()` and `raise()` manage handlers
  for signals raised with `raise()`.
* `setjmp`/`longjmp` are written in assembler.
* `setlocale()` knows only the `"C"` locale.
* `getenv()` returns `NULL`, `system()` returns -1.
* `rand()` returns values from 0 to 32767 (`RAND_MAX`).

### `<sparrow.h>`

| Function | Meaning |
|----------|---------|
| `int __bios_putc(int c)` | output a character via the BIOS |
| `int __bios_getc(void)` | wait for a key |
| `int __bios_poll(void)` | read a key, -1 if none is pressed |
| `int __bios(int fn, int a, int x)` | any BIOS function (`SWI2`) with B = `fn`, A = low byte of `a`, X = `x`; returns D, X after the call is in `__bios_x` |
| `unsigned long __jiffies(void)` | 50 Hz counter |
| `__stdin_echo` | 1: echo input (default), 0: no echo |
| `PEEK(addr)`, `POKE(addr, value)` | memory access |

---

## 9. Calling convention and assembler

### Registers

| Register | Use |
|----------|-----|
| U | frame pointer, preserved by every function |
| S | stack |
| D, W, X, Y | scratch, not preserved |
| DP | not used and not changed by the compiler |

### Parameters and return values

* Arguments are pushed from right to left; the caller removes them.
* `char`, `short`, `int`, pointers and `enum` use 2 bytes; a `char` is
  in the lower (second) byte.
* `long` uses 4 bytes (big endian), `long long` and `double` 8 bytes,
  `_Complex` types are passed like structures.
* `float` uses 4 bytes if the prototype says `float`, otherwise it is
  passed as `double` (8 bytes).
* Structures and unions are copied to the stack.
* Return values: `char`, `_Bool`, `int`, pointers in **D** (`char`
  sign or zero extended), `long` in **Q** (D = high word, W = low word).
* For functions returning `float`, `double`, `long long`, a complex
  number or a structure the caller pushes a pointer to a result buffer
  last. The function writes the result there (`float` and `double` as
  an 8 byte `double`).
* Inside an expression `long long` and `double` values are kept on the
  S stack (8 bytes, most significant byte first).

### Stack frame

```
_func   PSHS  U
        TFR   S,U
        LEAS  -n,S        ; locals at -1,U ... -n,U
        ...
        TFR   U,S
        PULS  U,PC
```

The first parameter is at `4,U`, with a result buffer at `6,U` (the
buffer pointer is at `4,U`). Functions without parameters and without
local variables have no frame.

### Names

| C | BS9 |
|---|-----|
| global function or variable `name` | `_name` |
| `static` at file scope | `S<n>_name` (n = file number) |
| `static` in a function | `S$<n>_name` |
| runtime routines | `___name` (e.g. `___lmul`, `___dadd_s`) |

### Inline assembler

```c
int twice(int x)
{
   asm("        LDD   4,U\n"
       "        LSLD");          /* result in D */
}
```

The text is copied unchanged into the BS9 file; lines without leading
blanks are labels. At file scope `asm()` may contain complete routines.
Labels defined there are included only if the program uses them.

### Runtime library in assembler

`lib/runtime.as9` (startup, 16/32 bit arithmetic, `setjmp`, BIOS),
`lib/llong.as9` (64 bit arithmetic), `lib/romfp.as9` (interface to
the IEEE 754 library of the ROM) and `lib/float.as9` (floating
point for `--double`) consist of units separated by lines `*=====`. A unit is linked only if one of its labels is used. Other
`.as9` files in the library directory are handled the same way.

---

## 10. Program size and optimisation

With only 54.25 KB available (24 KB with `--rom-on`), CC99 takes care of the
code size:

* **Only what is used is linked:** starting from the startup code, CC99
  includes only reachable functions, data and assembler units.
* Floating point support of `printf`/`scanf` is linked only if needed.
* Constant expressions are evaluated at compile time, simple operands
  are used directly as memory operands, `char` comparisons use 8 bit
  instructions, `*p++` uses `LEAX`.
* A peephole optimiser removes redundant jumps, loads, compares and
  dead code (`-O0` switches it off).
* BS9 shortens long branches and `JSR` automatically.

Typical sizes: `printf("%d")` gives about 4 KB, a program with
`printf` and floating point about 7 KB (10.6 KB with `--double`, where
the floating point operations themselves take about 2 KB and the
`long long` operations up to 1 KB).

If code and data end above `$FAFF` (`$7FFF` with `--rom-on`), the compiler stops with the error
`program too large` (from BS9). Whether the stack is large enough at
run time depends on the program.

With `-k` the `.as9`, `.ls9` and `.sym` files are kept;
`tools/sizes.py program.sym` lists the largest functions. With
`spechtrun -p` and `tools/profile.py program.sym` you see in which
functions a program spends its time.

---

## 11. Testing with Specht

`tools/spechtrun` contains a test runner that uses the **Specht**
simulator from the Sparrow09 repository unchanged (`#include
"specht.c"`). It needs no SDL library and no window:

1. It boots the real Sparrow ROM until BASIC waits for a key.
2. It loads the `.x` file like `LOAD`.
3. It types `SYS $xxxx` into the keyboard buffer.
4. Everything the BIOS writes to the console goes to stdout; when the
   program reads from the keyboard, the input comes from stdin (end of
   file as Ctrl-D).
5. When the program returns to BASIC, `spechtrun` exits with the exit
   status of the program (register B).

```
cd tools/spechtrun
make SPECHT=/path/to/sparrow09/software/specht/specht.c
tools/build_rom.sh /path/to/sparrow09 tests     # sparrow.rom + sparrow.sym
tools/spechtrun/spechtrun -r tests/sparrow.rom -y tests/sparrow.sym hello.x
```

| Option | Meaning |
|--------|---------|
| `-r file` | ROM (default `sparrow.rom`) |
| `-y file` | symbol file of the ROM (default `sparrow.sym`) |
| `-n count` | maximum number of executed instructions |
| `-v` | show load address, entry point and instruction count |
| `-t` | show the last instruction addresses after a crash |
| `-p` | profile: executed instructions per address to `specht.prof` |

Exit codes: status of the program, 124 = instruction limit reached,
125 = file cannot be loaded.

**Note on the ROM:** the ROM sources do not assemble with the current
BS9 (see [section 12](#12-limits-and-known-differences)).
`tools/build_rom.sh` therefore works on a copy and adapts it; the
result is byte identical with a ROM built by an older BS9 version.

### Regression tests

```
make test                 # tests/run_tests.sh
CTS=/path/to/c-testsuite make test
```

`tests/run_tests.sh` compiles the programs in `tests/c` with
`--double` and those in `tests/short` in the default mode, runs them in Specht and compares the
output. With Python and numpy random IEEE test vectors for all floating
point operations (double and, in the default mode, single precision with the ROM library) are
generated and checked,
with Python random vectors for all `long long` operations (checked
against Python's integer arithmetic). Specht must run the v6 ROM
(`sparrow.rom` and `sparrow.sym` from `software/ROM`). With `CTS` the C89 and C99 tests
of the [c-testsuite](https://github.com/c-testsuite/c-testsuite) are
run with `--double`: 208 of 218 pass (42 of 43 C99 tests); the others need a 32 bit
`int`, files or GNU extensions (statement expressions).

---

## 12. Limits and known differences

* No file system in `stdio` (`fopen` returns `NULL`).
* No statement expressions `({...})` or other GNU extensions.
* Floating point exceptions are not raised by the arithmetic
  (`<fenv.h>`), the rounding mode cannot be changed. `__STDC_IEC_559__`
  is therefore not defined, although the arithmetic itself follows
  IEEE 754.
* `#pragma STDC ...` is accepted and ignored (`FP_CONTRACT` has no
  effect, `fma` is a library function).
* Locales: only `"C"`; wide characters beyond 255 cannot be converted
  to multibyte characters (`EILSEQ`).
* At most 255 arguments per call.
* BS9 allows 8000 symbols; a program of about 20 KB needs about 1000.
* The floating point, `long long` and division routines are not
  reentrant (static work areas).
* `printf` prints zeros beyond 17 significant digits (9 in the default
  mode) instead of the exact decimal expansion of the binary value.
* Only the Sparrow09 v6 ROM is supported.

### Observations on BS9, the ROM and Specht

These points came up during development:

* The ROM (`software/ROM`) no longer assembles with the current BS9:
  * `bios.as9` (line 783 ff.) defines `K_FLDA` … `K_LOAD` as labels,
    `api.as9` (line 91 ff.) defines the same names as constants. Since
    "Detect duplicate labels" this is an error although the values are
    equal.
  * `FCB` is used with 16 bit values (e.g. `basic.as9` line 569,
    `monitor.as9` line 76). Since "Align n,PC and FCB with lwasm" this
    is an error; `BYTE` produces the same code.
* `software/asm/hello.as9` calls the macro as `CALL    PUTS`; the new
  macro syntax requires `CALL(PUTS)`.
* Specht: `DIVQ` sets N and Z from the low byte of W (`Set_Byte_Flags`)
  and does not detect an overflow of the signed quotient. CC99 does not
  use these flags.

---

## 13. Structure of the compiler

| File | Content |
|------|---------|
| `main.c` | command line, options, reading the library, running BS9 |
| `tokenize.c` | tokenizer, trigraphs, line splicing |
| `preprocess.c` | preprocessor (macro expansion with hide sets) |
| `parse.c` | parser, type checking, constant evaluation, initialisers, VLAs, lowering of complex arithmetic |
| `type.c` | types and the usual arithmetic conversions |
| `codegen.c` | 6309 code generator, peephole optimiser, linking |
| `lib/` | C library (C) and runtime (`runtime.as9`, `llong.as9`, `float.as9`, `romfp.as9`) |
| `include/` | headers |
| `tools/spechtrun` | test runner using Specht |
| `tests/` | regression tests |

The structure of tokenizer, preprocessor and parser follows the
pattern of *chibicc* (Rui Ueyama); code generator, library and runtime
were written for the Sparrow09 (CC9) and extended for C99. The floating point algorithms follow
*SoftFloat* (John R. Hauser).

CC99 is released into the public domain (Unlicense, see `LICENSE`).
