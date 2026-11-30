# CC99 Handbuch

*English version: [MANUAL.md](MANUAL.md)*

CC99 ist ein C99-Compiler (ISO/IEC 9899:1999) für den **Sparrow09**,
den 6309-Selbstbaurechner. Er läuft auf jedem Rechner mit einem
Standard-C-Compiler (Linux, macOS, Windows), erzeugt Quelltext für den
Assembler **BS9** und ruft BS9 auf. Das Ergebnis ist eine Sparrow-Datei
(`.x`), die auf dem Sparrow09 mit `LOAD` geladen und mit `RUN` gestartet
wird.

---

## Inhalt

1. [Übersetzen und Installieren](#1-übersetzen-und-installieren)
2. [Aufruf](#2-aufruf)
3. [Programme auf dem Sparrow09 starten](#3-programme-auf-dem-sparrow09-starten)
4. [Speicheraufteilung](#4-speicheraufteilung)
5. [Sprachumfang](#5-sprachumfang)
6. [Datentypen](#6-datentypen)
7. [Gleitkomma](#7-gleitkomma)
8. [Die C-Bibliothek](#8-die-c-bibliothek)
9. [Aufrufkonvention und Assembler](#9-aufrufkonvention-und-assembler)
10. [Programmgröße und Optimierung](#10-programmgröße-und-optimierung)
11. [Testen mit Specht](#11-testen-mit-specht)
12. [Grenzen und bekannte Abweichungen](#12-grenzen-und-bekannte-abweichungen)
13. [Aufbau des Compilers](#13-aufbau-des-compilers)

---

## 1. Übersetzen und Installieren

```
make                      # erzeugt cc99
make install              # nach /usr/local (PREFIX=... ändert das Ziel)
make WIN=y                # Windows-Version mit MinGW
```

`make install` kopiert `cc99` nach `$PREFIX/bin` sowie die Bibliothek
nach `$PREFIX/lib/cc99/lib` und die Header nach `$PREFIX/lib/cc99/include`.

CC99 sucht seine Dateien relativ zum eigenen Programm:

| Was | Gesucht in |
|-----|------------|
| Bibliothek | `<cc99-Verzeichnis>/lib`, sonst `<cc99-Verzeichnis>/../lib/cc99/lib`, oder `-L` |
| Header | `<Bibliothek>/../include`, sonst `<cc99-Verzeichnis>/include` |
| BS9 | `<cc99-Verzeichnis>/bs9`, sonst `bs9` im `PATH`, oder `-B` |

Ohne Installation kann CC99 direkt im Quellverzeichnis benutzt werden.

---

## 2. Aufruf

```
cc99 [Optionen] datei.c ...
```

Alle angegebenen C-Dateien und die C-Bibliothek werden zusammen zu
**einem** Programm übersetzt. Es gibt keinen getrennten Linker: CC99
übersetzt alles in eine BS9-Quelldatei, nimmt dabei nur die Funktionen
und Daten auf, die vom Programm wirklich erreicht werden, und lässt
BS9 die Sparrow-Datei schreiben.

| Option | Bedeutung |
|--------|-----------|
| `-o datei` | Ausgabedatei (Voreinstellung: erste Quelldatei mit `.x`) |
| `-S` | Nur BS9-Quelltext (`.as9`) schreiben, nicht assemblieren |
| `-E` | Nur Präprozessor, Ausgabe auf stdout |
| `-I pfad` | Zusätzliches Include-Verzeichnis |
| `-D name[=wert]` | Makro definieren |
| `-U name` | Makro löschen |
| `-L pfad` | Bibliotheksverzeichnis |
| `-B pfad` | BS9-Programm |
| `-funsigned-char` | `char` ohne Vorzeichen (Voreinstellung: mit Vorzeichen) |
| `-nostdlib` | Ohne C-Bibliothek übersetzen |
| `-O0` | Peephole-Optimierer abschalten |
| `-w` | Keine Warnungen |
| `-k` | `.as9`, `.ls9` und `.sym` nach dem Assemblieren behalten |
| `-v` | Aufruf von BS9 anzeigen |
| `--org=ADR` | Ladeadresse (Voreinstellung `$2000`) |
| `--stack=ADR` | Anfangswert des Stackzeigers (Voreinstellung `$1D00`, mit `--rom-on` `$8000`) |
| `--rom-on` | ROM eingeschaltet lassen: Programm, Daten und Heap unter `$8000` |
| `--short` | `double` = `float`, `long long` = `long` (nicht C99, siehe Abschnitt 7) |
| `--no-header` | Kein Sparrow-Kopf und keine BASIC-Zeile, reine Binärdatei |
| `--version` | Version anzeigen |

Adressen können dezimal, mit `$` oder mit `0x` angegeben werden.

Beispiele:

```
cc99 hello.c                    # -> hello.x
cc99 -o spiel.x main.c grafik.c # mehrere Dateien
cc99 -S -o test.as9 test.c      # Assemblerausgabe ansehen
```

Fehlermeldungen zeigen Datei, Zeile, die Quellzeile und die Stelle:

```
test.c:4: error: expected ';' or ','
       return x;
       ^
```

Ein Aufruf einer Funktion, die nirgends definiert ist, wird vor dem
Assemblieren gemeldet (`undefined reference to 'name'`).

---

## 3. Programme auf dem Sparrow09 starten

Die erzeugte `.x`-Datei hat das Sparrow-Format: 8 Byte Kopf (`S`,
Bank, Ladeadresse, Länge, Prüfsumme 0), danach eine BASIC-Zeile

```
2026 SYS $200F
```

und das Programm. Auf dem Sparrow09:

```
LOAD "HELLO.X"
RUN
```

`RUN` führt die BASIC-Zeile aus und springt mit `SYS` in das
C-Programm. Am Ende von `main()` (oder bei `exit()`) kehrt das
Programm zu BASIC zurück. Die BASIC-Register und der BASIC-Stack
bleiben erhalten.

Mit `--no-header` entsteht eine reine Binärdatei ohne Kopf; der
Einsprung liegt dann an der Ladeadresse.

---

## 4. Speicheraufteilung

```
$0000-$1FFF  gemeinsames RAM: BIOS, BASIC, Puffer
  $1300-$1CFF  C-Stack (wächst ab $1D00 nach unten, --stack)
  $1D00-$1FFF  BASIC-(Maschinen-)Stack
$1FF8        Sparrow-Kopf (8 Bytes, nur in der Datei)
$2000        BASIC-Zeile "2026 SYS $200F"
$200F        Startcode (__start)
             Programmcode
             initialisierte Daten
__eop        Ende der Datei
             nicht initialisierte Daten (beim Start gelöscht)
__end        Beginn des Heaps (malloc), wächst nach oben
   ...
$FDFF        Ende des Heaps
$FE00-$FEFF  E/A
$FF00-$FFFF  gemeinsames ROM (Vektoren, K_SETOPR, Interrupt-Trampoline)
```

Der Startcode schaltet das ROM `$8000-$FDFF` ab. Ein Programm hat
deshalb **55,5 KB** (`$2000-$FDFF`, 56832 Bytes) für Code, Daten und
Heap; der Stack liegt im gemeinsamen RAM (2,5 KB). Der Startcode

1. rettet die BASIC-Register und den BASIC-Stackzeiger,
2. setzt den C-Stack auf `STACK_TOP`,
3. schaltet das ROM mit `K_SETOPR` ab (`JSR [$FFE0]`, A = `$20`:
   Bank 0, ROM aus; `BIOS_OPR` = `$20`),
4. löscht die nicht initialisierten Daten,
5. ruft `main(0, NULL)` und danach `exit()` auf; `exit()` schaltet das
   ROM wieder ein (`K_SETOPR` mit A = 0), bevor es zu BASIC zurückkehrt.

Dazu wird das ROM mit dem Schattenregister `BIOS_OPR` und dem Vektor
`K_SETOPR` gebraucht (`software/ROM` ab November 2026). Seine
Trampoline für Interrupts und `SWI2` im gemeinsamen ROM retten die
Speicherbelegung, schalten für die Behandlung das ROM ein und stellen
danach die alte Belegung wieder her. Die Interrupts bleiben deshalb
eingeschaltet, und BIOS-Aufrufe funktionieren auch bei abgeschaltetem
ROM. Mit einem älteren ROM lässt der Startcode das ROM eingeschaltet;
Programme, die oberhalb von `$8000` enden, brechen dann mit der Meldung
`PROGRAM NEEDS THE ROM WITH K_SETOPR (ROM OFF)` ab, kleinere laufen wie
mit `--rom-on` (Heap bis `$7FFF`).

**Der Stack muss auch bei eingeschaltetem ROM sichtbar sein:** Eine
Interrupt-Routine oder ein BIOS-Aufruf läuft auf dem Stack des
Programms bei eingeschaltetem ROM. Der Stack muss deshalb im
gemeinsamen RAM (`$0200-$1E00`) oder in Bank 0 unter `$8000` liegen,
nie bei `$8000-$FDFF`; andere Werte für `--stack` weist CC99 ab. Die
Voreinstellung `$1D00` benutzt den Bereich `$1300-$1CFF`, den BIOS und
BASIC nicht belegen (FCBs bei `$1200-$12FF`, BASIC-Stack ab `$1FFF`
abwärts). Programme, die mehr als 2,5 KB Stack brauchen (tiefe
Rekursion, große lokale Felder, VLAs), können den Stack in Bank 0
legen, z.B. `--stack=$8000`: Code, Daten und Heap müssen dann 512 Bytes
unter dem Stack enden.

`--rom-on` ergibt die Aufteilung von CC9: Das ROM bleibt eingeschaltet,
der Stack beginnt bei `$8000`, und Code, Daten, Heap und Stack teilen
sich **24 KB** (`$2000-$7FFF`). Das ist für Programme nötig, die
Routinen im abschaltbaren ROM (`$8000-$FDFF`) direkt mit `JSR` aufrufen.

**BIOS-Aufrufe:** Das BIOS schaltet RAM-Bänke um; die Bibliothek ruft
es auf dem BASIC-Stack im gemeinsamen RAM auf. Bei abgeschaltetem ROM
dürfen Daten, die einer BIOS-Funktion über ihre Adresse übergeben
werden (z.B. die Zeichenkette für `PUTS`), nicht bei `$8000-$FDFF`
liegen: Das BIOS liest sie bei eingeschaltetem ROM. `PEEK`/`POKE` auf
`$8000-$FDFF` greifen auf das RAM zu.

---

## 5. Sprachumfang

CC99 übersetzt den vollen Sprachumfang von C99. Er beruht auf CC9, dem
C89-Compiler für den Sparrow09, und übersetzt ebenso jedes C89-Programm.

C89:

* alle Datentypen einschließlich `float`, `double`, `long double`,
  `struct`, `union`, Bitfelder, `enum`, `typedef`
* Zeiger, mehrdimensionale Felder, Funktionszeiger, komplexe
  Deklaratoren (`int (*f(int))(int, int)`)
* Strukturen als Parameter, Rückgabewert und bei Zuweisungen
* Initialisierer für Felder, Strukturen und Unions, auch geschachtelt
  und unvollständig geklammert, Größe aus dem Initialisierer (`int a[] = ...`)
* `static` und `extern` auf Datei- und Blockebene, mehrere
  Übersetzungseinheiten
* Funktionen mit variabler Parameterzahl (`<stdarg.h>`)
* alte Funktionsdefinitionen (K&R-Stil) und Funktionen ohne Prototyp
  mit den Standard-Argumentumwandlungen
* `switch` mit `int`-, `long`- und `long long`-Werten, `goto`, alle Schleifen
* der vollständige Präprozessor: Makros mit Parametern, `#` und `##`,
  `#if`/`#elif` mit `defined`, `#include`, `#line`, `#error`,
  `#pragma once`, Trigraphen, `__FILE__`, `__LINE__`, `__DATE__`,
  `__TIME__`, `__STDC__`

C99:

* `long long` und `unsigned long long` (64 Bit), Konstanten mit `LL`,
  `ULL`, 64-Bit-Arithmetik in `#if`
* `_Bool` (mit `<stdbool.h>`): jede Umwandlung nach `_Bool` ergibt 0
  oder 1
* `_Complex` (`float`, `double` und `long double _Complex`), imaginäre
  Konstanten (`2.0i`, `I` aus `<complex.h>`), `__real__` / `__imag__`
* Felder variabler Länge (VLA), auch mehrdimensional, als Parameter
  (`int m[n][n]`, `int a[*]`) und in `sizeof`; der Speicher wird beim
  Verlassen des Blocks freigegeben (auch mit `break`, `continue`,
  `goto`)
* benannte Initialisierer (`.element =`, `[index] =`, geschachtelt),
  zusammengesetzte Literale (`(struct point){ 1, 2 }`), nicht konstante
  Initialisierer für lokale Felder und Strukturen
* Deklarationen an beliebiger Stelle im Block und im ersten Teil von
  `for`
* `inline`-Funktionen (Bedeutung nach C99: eine `inline`-Definition
  ohne `extern` gilt nur in ihrer Übersetzungseinheit), `restrict`,
  `static` und Qualifizierer in Feldparametern (`int a[static 3]`)
* flexible Feldelemente (`struct s { int n; char d[]; };`)
* hexadezimale Gleitkommakonstanten (`0x1.8p3`)
* `__func__`, `//`-Kommentare, Universal Character Names (`\u00e4`) und
  UTF-8-Buchstaben in Bezeichnern, Zeichenketten und breiten
  Zeichenkonstanten
* Makros mit variabler Parameterzahl (`__VA_ARGS__`), leere
  Makroargumente, `_Pragma`
* Erreicht `main` die schließende `}`, ist der Rückgabewert 0
* `_Static_assert` und `_Generic` aus C11 gibt es als Erweiterung
  (`<tgmath.h>` ist mit `_Generic` geschrieben)

### Vordefinierte Makros

| Makro | Wert |
|-------|------|
| `__STDC__` | 1 |
| `__STDC_VERSION__` | `199901L` |
| `__STDC_HOSTED__` | 1 |
| `__CC99__` | 1 |
| `__SPARROW09__`, `__6309__`, `__6809__`, `__BIG_ENDIAN__` | 1 |
| `__CHAR_UNSIGNED__` | 1, nur mit `-funsigned-char` |
| `__CC99_SHORT__` | 1, nur mit `--short` |

### Erweiterungen

* `$` in Bezeichnern
* Inline-Assembler: `asm("...")` als Anweisung oder auf Dateiebene
  (siehe [Abschnitt 9](#9-aufrufkonvention-und-assembler))
* `__attribute__((...))` und `__extension__` werden ignoriert
* `#pragma push_macro("name")` / `#pragma pop_macro("name")`
* `_Static_assert(ausdruck, "text")` und `_Generic` (C11)
* `__real__`, `__imag__` (GNU), auch als L-Werte
* Aufruf einer nicht deklarierten Funktion: Warnung, Deklaration als
  `int name()` (wie in C89; C99 verlangt eine Meldung)

---

## 6. Datentypen

Der 6309 ist eine Big-Endian-CPU. Es gibt keine Ausrichtung: alle Typen
und Strukturelemente liegen auf beliebigen Adressen, Strukturen haben
keine Füllbytes.

| Typ | Größe | Bereich |
|-----|-------|---------|
| `char` | 1 | -128..127 (mit `-funsigned-char`: 0..255) |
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
| `float _Complex` | 8 | zwei `float` (zuerst der Realteil) |
| `double _Complex`, `long double _Complex` | 16 | zwei `double` |
| Zeiger | 2 | |
| `enum` | 2 | wie `int` |

`size_t` ist `unsigned int`, `ptrdiff_t`, `wchar_t` und `wint_t` sind
`int`, `intmax_t` ist `long long`. `L"..."` erzeugt ein Feld aus
16-Bit-Zeichen; UTF-8-Folgen und `\u`-Namen in breiten Zeichenketten
und Zeichenkonstanten ergeben den Unicode-Wert (bis `\uFFFF`).

Ein Feld variabler Länge wird auf dem Stack angelegt; die Variable
selbst enthält einen Zeiger auf die Daten. Die Größe wird beim
Ausführen der Deklaration berechnet; `sizeof` eines VLA wird zur
Laufzeit ausgerechnet.

**Bitfelder** liegen in 16-Bit-Einheiten und werden vom höchstwertigen
Bit an belegt. Ein Bitfeld passt immer in eine Einheit (höchstens 16
Bit); passt es nicht mehr in die angefangene Einheit, beginnt eine neue.
`int`-Bitfelder haben ein Vorzeichen. `enum`-Bitfelder sind
vorzeichenlos, wenn das `enum` keine negativen Werte hat (wie bei GCC).

Division und Rest ganzer Zahlen runden zur Null hin; der Rest hat das
Vorzeichen des Dividenden. `>>` auf negative Werte schiebt arithmetisch.
Eine Division durch 0 löst die Ausnahme der CPU aus (Monitor).

---

## 7. Gleitkomma

`float` und `double` sind IEEE-754-Zahlen. Die Grundrechenarten,
Vergleiche und Umwandlungen sind in Assembler geschrieben
(`lib/float.as9`) und runden genau nach IEEE 754 (round to nearest
even), einschließlich denormalisierter Zahlen, Unendlich und NaN. Die
Ergebnisse sind bitgleich mit denen eines PCs; das wird mit zufälligen
Testvektoren geprüft.

Rechnungen werden in `double`-Genauigkeit ausgeführt, `float` ist nur
ein Speicherformat: Ergebnisse vom Typ `float` werden beim Zuweisen,
bei Umwandlungen und bei `float`-Operationen auf `float`-Genauigkeit
gerundet (`FLT_EVAL_METHOD` ist 0).

Auch die `long long`-Arithmetik ist in Assembler geschrieben
(`lib/llong.as9`): Addition, Subtraktion und die Bitoperationen
arbeiten direkt auf dem Stack, Multiplikation und Division brauchen 64
Schritte. Die Umwandlungen zwischen `long long` und `double` runden
genau.

Komplexe Zahlen sind Objekte aus zwei reellen Zahlen. Der Compiler
zerlegt komplexe Ausdrücke in reelle Operationen; die Division benutzt
das Verfahren von Smith (`__cdivd` in der Bibliothek), damit keine
Zwischenergebnisse überlaufen. Die Funktionen aus `<complex.h>` sind in
C geschrieben.

`<fenv.h>`: Es wird immer „zur nächsten Zahl“ gerundet (`fesetround`
akzeptiert nur `FE_TONEAREST`). Die Arithmetik setzt die
Ausnahme-Flags nicht; sie lassen sich aber mit `feraiseexcept`,
`fetestexcept` usw. setzen und abfragen.

Die Gleitkommaroutinen benutzen feste Arbeitsbereiche im Speicher und
sind deshalb nicht reentrant: In Interrupt-Routinen darf nicht mit
Gleitkommazahlen gerechnet werden.

Die mathematischen Funktionen in `<math.h>` sind in C geschrieben.
`sin`, `cos`, `tan`, `exp`, `log`, `atan` und ihre Verwandten werten
nach einer Argumentreduktion feste Polynome aus (die Kerne von
fdlibm); sie wurden mit exakten Werten (mpmath) verglichen und sind
auf eine Einheit der letzten Stelle genau, `pow` auf etwa 10. Die
C99-Funktionen wurden mit der GNU C-Bibliothek verglichen: die meisten
Ergebnisse weichen um höchstens 2 Einheiten der letzten Stelle ab,
`erfc`, `lgamma` und `tgamma` um etwa 10 (mehr in der Nähe der
Nullstellen von `lgamma`). Die
Klassifizierungsmakros (`fpclassify`, `isnan`, `isinf`, `signbit`, …),
`INFINITY`, `NAN` und die Vergleichsmakros (`isless`, …) sind
vorhanden. Alle Funktionen gibt es auch in den Fassungen mit `f` und
`l`; sie rechnen in `double`.

### `--short`: einfache Genauigkeit und 32-Bit-`long long`

Mit `--short` sind `double` und `long double` derselbe Typ wie `float`
(IEEE 754 binary32, `sizeof` 4), und `long long` ist derselbe Typ wie
`long` (32 Bit). Die komplexen Typen ändern sich entsprechend
(`double _Complex` hat 8 Bytes). Das entspricht nicht C99 (dort hat
`double` mindestens 10 Dezimalstellen und `long long` mindestens
64 Bit), aber die Programme werden schneller und brauchen weniger
Speicher für ihre Daten. Das Makro `__CC99_SHORT__` ist definiert, und
die Header passen sich an: `DBL_DIG` ist 6, `DBL_MAX` etwa 3,4e38,
`LLONG_MAX` ist `LONG_MAX`, `int64_t` und `uint64_t` gibt es nicht,
`%lld` liest ein `long`.

* Gleitkommawerte liegen wie `long`-Werte im Register Q (statt mit
  8 Bytes auf dem Stack) und werden mit 4 Bytes übergeben,
  zurückgegeben und gespeichert. Gleitkommakonstanten ohne Endung sind
  `float`.
* Die Arithmetik ist eine eigene Bibliothek für einfache Genauigkeit
  (`lib/sfloat.as9`), ebenfalls bitgenau (Rundung zur nächsten geraden
  Zahl, denormalisierte Zahlen, Unendlich, NaN); geprüft mit
  Zufallstestvektoren gegen numpy.
* Die mathematischen Funktionen benutzen kürzere, für einfache
  Genauigkeit angepasste Polynome (genau auf eine Einheit der letzten
  Stelle).
* `printf` gibt den exakten Dezimalwert einer Zahl aus (bei jeder
  Genauigkeit richtig gerundet), `strtod` und `scanf` runden richtig;
  beides ist gegen die GNU C-Bibliothek geprüft.
* Das ganze Programm einschließlich der Bibliothek wird mit `--short`
  übersetzt; Code beider Modi lässt sich nicht mischen (CC99 übersetzt
  die Bibliothek ohnehin immer zusammen mit dem Programm).

Geschwindigkeit (ausgeführte Befehle in Specht):

| Operation | `double` | `--short` |
|---|---|---|
| Addition | 294 | 157 |
| Multiplikation | 965 | 174 |
| Division | 2786 | 587 |
| `sin` | 13 700 | 4 200 |
| `exp` | 17 700 | 5 600 |
| `log` | 22 400 | 6 900 |
| `sqrt` | 19 900 | 4 700 |

`examples/mandel.c` braucht mit `double` 90 Millionen Befehle, mit
`--short` 27 Millionen. Der Code der Gleitkommabibliothek ist in beiden
Modi etwa gleich groß; Speicher sparen die Daten (4 statt 8 Bytes pro
Wert) und bei `long long` die kleinere Laufzeitbibliothek
(`tests/c/t_llong.c` braucht normal 14,5 KB, mit `--short` 10,5 KB).

---

## 8. Die C-Bibliothek

Alle Header von C99 sind vorhanden: `assert.h`, `complex.h`,
`ctype.h`, `errno.h`, `fenv.h`, `float.h`, `inttypes.h`, `iso646.h`,
`limits.h`, `locale.h`, `math.h`, `setjmp.h`, `signal.h`, `stdarg.h`,
`stdbool.h`, `stddef.h`, `stdint.h`, `stdio.h`, `stdlib.h`, `string.h`,
`tgmath.h`, `time.h`, `wchar.h`, `wctype.h`. Dazu kommt `sparrow.h` mit
Funktionen für den Sparrow09.

### Ein- und Ausgabe

* `stdout` und `stderr` schreiben über die BIOS-Funktion `PUTC` auf die
  Konsole (Bildschirm oder serielle Schnittstelle, je nach Schalter).
  Ein `'\n'` wird vom BIOS als Zeilenwechsel ausgegeben.
* `stdin` liest zeilenweise über `GETC`. Die Eingabe wird angezeigt
  (Echo); Backspace (`$08` oder `$7F`) löscht das letzte Zeichen; mit
  RETURN wird die Zeile an das Programm übergeben. **Ctrl-D** am
  Zeilenanfang bedeutet Dateiende (`EOF`). Mit `__stdin_echo = 0`
  (aus `<sparrow.h>`) wird das Echo abgeschaltet.
* `printf`, `fprintf`, `sprintf`, `snprintf`, `vprintf`, `vsnprintf`
  usw. können alle Umwandlungen von C99: `%d %i %u %o %x %X %c %s %p %n
  %% %e %E %f %F %g %G %a %A` mit Flags, Breite, Genauigkeit, `*` und
  den Längenangaben `hh h l ll j z t L`; `%ls` und `%lc` geben breite
  Zeichen aus.
* `scanf`, `fscanf`, `sscanf`, `vscanf`, `vfscanf`, `vsscanf` mit
  `%d %i %u %o %x %c %s %[ %a %e %f %g %n %p`, `*`, Breite und denselben
  Längenangaben; Gleitkommazahlen dürfen wie bei `strtod` hexadezimal
  sein oder `inf`, `infinity`, `nan` und `nan(...)` lauten.
* Die Ausgabe von Gleitkommazahlen in `printf` und ihr Einlesen in
  `scanf` wird nur dann mitgebunden, wenn das Programm irgendwo mit
  Gleitkommazahlen arbeitet, die `long long`-Umwandlungen nur, wenn es
  `long long` benutzt, und `%a` nur, wenn eine Zeichenkette des
  Programms `%a` enthält. Ein Programm mit `printf` ist ohne Gleitkomma
  etwa 4 KB groß, mit Gleitkomma etwa 10,5 KB.
* `<wchar.h>` arbeitet in der Umgebung „C“: ein Multibyte-Zeichen ist
  ein Byte. Die Funktionen für breite Zeichenketten und Umwandlungen,
  `fgetwc`/`fputwc` und die Familien `wprintf`/`wscanf` sind vorhanden
  (`%ls` in `wscanf` wird nicht unterstützt).
* Ein Dateisystem gibt es noch nicht: `fopen()` liefert `NULL` mit
  `errno = ENOENT`, `remove()` und `rename()` scheitern.

### Speicher

`malloc`, `calloc`, `realloc` und `free` verwalten den Bereich
zwischen dem Programmende (`__end`) und `$FDFF` (mit `--rom-on` oder
einem älteren ROM `$7FFF`). Liegt der Stack in Bank 0 über dem Heap,
bleiben zu ihm hin mindestens 512 Bytes frei.

### Zeit

`clock()` liefert den 50-Hz-Zähler des BIOS (`CLOCKS_PER_SEC` = 50).
Der Sparrow09 hat noch keine Uhrzeit für C-Programme: `time()` liefert
`(time_t)-1`. `gmtime`, `localtime`, `mktime`, `asctime`, `ctime`,
`strftime` und `difftime` sind vorhanden und rechnen ab 1970.

### Sonstiges

* `exit()` ruft die mit `atexit()` eingetragenen Funktionen auf und
  kehrt zu BASIC zurück; der Rückgabewert steht danach im Register D.
  `_Exit()` kehrt zurück, ohne sie aufzurufen.
* `<stdlib.h>`: `strtoll`, `strtoull`, `atoll`, `llabs`, `lldiv`,
  `strtof`, `strtold`; `<inttypes.h>`: `imaxabs`, `imaxdiv`,
  `strtoimax`, `strtoumax` und die Makros `PRI...`/`SCN...`.
* `strftime` kennt alle Umwandlungen von C99 einschließlich
  `%F %T %G %g %V %u`; die Zusätze `E` und `O` werden ignoriert.
* `abort()` löst `SIGABRT` aus. `signal()` und `raise()` verwalten
  Funktionen für Signale, die mit `raise()` ausgelöst werden.
* `setjmp`/`longjmp` sind in Assembler geschrieben.
* `setlocale()` kennt nur die Umgebung `"C"`.
* `getenv()` liefert `NULL`, `system()` liefert -1.
* `rand()` liefert Werte von 0 bis 32767 (`RAND_MAX`).

### `<sparrow.h>`

| Funktion | Bedeutung |
|----------|-----------|
| `int __bios_putc(int c)` | Zeichen über das BIOS ausgeben |
| `int __bios_getc(void)` | Auf eine Taste warten |
| `int __bios_poll(void)` | Taste lesen, -1 wenn keine gedrückt ist |
| `int __bios(int fn, int a, int x)` | Beliebige BIOS-Funktion (`SWI2`) mit B = `fn`, A = unteres Byte von `a`, X = `x`; liefert D, X danach steht in `__bios_x` |
| `unsigned long __jiffies(void)` | 50-Hz-Zähler |
| `__stdin_echo` | 1: Eingabe anzeigen (Voreinstellung), 0: ohne Echo |
| `PEEK(adr)`, `POKE(adr, wert)` | Speicherzugriff |

---

## 9. Aufrufkonvention und Assembler

### Register

| Register | Verwendung |
|----------|------------|
| U | Rahmenzeiger, wird von jeder Funktion erhalten |
| S | Stack |
| D, W, X, Y | frei, werden nicht erhalten |
| DP | wird vom Compiler nicht benutzt und nicht verändert |

### Parameter und Rückgabewerte

* Parameter werden von rechts nach links auf den Stack gelegt; der
  Aufrufer entfernt sie wieder.
* `char`, `short`, `int`, Zeiger und `enum` belegen 2 Bytes; ein `char`
  steht im unteren (zweiten) Byte.
* `long` belegt 4 Bytes (Big Endian), `long long` und `double` 8 Bytes,
  `_Complex`-Typen werden wie Strukturen übergeben.
* `float` belegt 4 Bytes, wenn der Prototyp `float` vorschreibt, sonst
  wird er als `double` (8 Bytes) übergeben.
* Strukturen und Unions werden vollständig auf den Stack kopiert.
* Rückgabe: `char`, `_Bool`, `int`, Zeiger in **D** (`char`
  vorzeichenrichtig erweitert), `long` in **Q** (D = höherwertiges Wort,
  W = niederwertiges).
* Gibt die Funktion `float`, `double`, `long long`, eine komplexe Zahl
  oder eine Struktur zurück, legt der Aufrufer zuletzt einen Zeiger auf
  einen Ergebnispuffer auf den Stack. Die Funktion schreibt das Ergebnis
  dorthin (`float` und `double` als 8-Byte-`double`).
* Innerhalb eines Ausdrucks liegen `long long`- und `double`-Werte auf
  dem Stack S (8 Bytes, höchstwertiges Byte zuerst).

### Stackrahmen

```
_func   PSHS  U
        TFR   S,U
        LEAS  -n,S        ; lokale Variablen bei -1,U ... -n,U
        ...
        TFR   U,S
        PULS  U,PC
```

Der erste Parameter liegt bei `4,U`, bei einem Ergebnispuffer bei `6,U`
(der Zeiger auf den Puffer steht bei `4,U`). Funktionen ohne Parameter
und ohne lokale Variablen haben keinen Rahmen.

### Namen

| C | BS9 |
|---|-----|
| globale Funktion oder Variable `name` | `_name` |
| `static` auf Dateiebene | `S<n>_name` (n = Nummer der Datei) |
| `static` in einer Funktion | `S$<n>_name` |
| Laufzeitroutinen | `___name` (z.B. `___lmul`, `___dadd_s`) |

### Inline-Assembler

```c
int twice(int x)
{
   asm("        LDD   4,U\n"
       "        LSLD");          /* Ergebnis in D */
}
```

Der Text wird unverändert in die BS9-Datei übernommen; Zeilen ohne
führende Leerzeichen sind Marken. Auf Dateiebene kann `asm()` ganze
Routinen enthalten. Dort definierte Marken werden nur aufgenommen,
wenn sie vom Programm benutzt werden.

### Laufzeitbibliothek in Assembler

`lib/runtime.as9` (Start, 16/32-Bit-Arithmetik, `setjmp`, BIOS),
`lib/llong.as9` (64-Bit-Arithmetik), `lib/sfloat.as9` (einfache
Genauigkeit für `--short`) und `lib/float.as9` (Gleitkomma)
bestehen aus Einheiten, die durch Zeilen
`*=====` getrennt sind. Eine Einheit wird nur gebunden, wenn eine ihrer
Marken benutzt wird. Weitere `.as9`-Dateien im Bibliotheksverzeichnis
werden ebenso behandelt.

---

## 10. Programmgröße und Optimierung

Da nur 55,5 KB zur Verfügung stehen (24 KB mit `--rom-on`), achtet CC99
auf die Codegröße:

* **Nur Benutztes wird gebunden:** Ausgehend vom Startcode nimmt CC99
  nur die erreichbaren Funktionen, Daten und Assemblereinheiten auf.
* Die Gleitkommaausgabe in `printf`/`scanf` wird nur bei Bedarf gebunden.
* Konstanten werden schon beim Übersetzen ausgerechnet, kleine
  Ausdrücke direkt mit dem Speicheroperanden verknüpft, Vergleiche von
  `char` mit 8-Bit-Befehlen ausgeführt, `*p++` mit `LEAX` erzeugt.
* Ein Peephole-Optimierer entfernt überflüssige Sprünge, Lade- und
  Vergleichsbefehle und toten Code (`-O0` schaltet ihn ab).
* BS9 kürzt lange Sprünge und `JSR` automatisch.

Richtwerte: `printf("%d")` ergibt etwa 4 KB, mit `%lld` etwa 5 KB, ein
Programm mit `printf` und Gleitkommarechnung etwa 10,5 KB; die
Gleitkomma-Grundrechenarten selbst belegen etwa 2 KB, die
`long long`-Operationen bis zu 1 KB.

Enden Code und Daten oberhalb von `$FDFF` (bei einem Stack in Bank 0:
weniger als 512 Bytes unter dem Stack), bricht der Compiler mit der
Meldung `program too large` (von BS9) ab. Ob der Stack
zur Laufzeit reicht, hängt vom Programm ab.

Mit `-k` bleiben `.as9`, `.ls9` und `.sym` erhalten; das Skript
`tools/sizes.py programm.sym` zeigt die größten Funktionen. Mit
`spechtrun -p` und `tools/profile.py programm.sym` sieht man, in welchen
Funktionen ein Programm seine Zeit verbringt.

---

## 11. Testen mit Specht

Im Verzeichnis `tools/spechtrun` liegt ein Testprogramm, das den
Simulator **Specht** aus dem Sparrow09-Repository unverändert benutzt
(`#include "specht.c"`). Es braucht keine SDL-Bibliothek und kein
Fenster:

1. Es startet das echte Sparrow-ROM, bis BASIC auf eine Taste wartet.
2. Es lädt die `.x`-Datei wie `LOAD`.
3. Es tippt `SYS $xxxx` in den Tastaturpuffer.
4. Alles, was das BIOS auf die Konsole schreibt, geht auf stdout;
   liest das Programm von der Tastatur, kommt die Eingabe von stdin
   (Dateiende als Ctrl-D).
5. Kehrt das Programm zu BASIC zurück, endet `spechtrun` mit dem
   Rückgabewert des Programms (Register B).

```
cd tools/spechtrun
make SPECHT=/pfad/zu/sparrow09/software/specht/specht.c
tools/build_rom.sh /pfad/zu/sparrow09 tests     # sparrow.rom + sparrow.sym
tools/spechtrun/spechtrun -r tests/sparrow.rom -y tests/sparrow.sym hello.x
```

| Option | Bedeutung |
|--------|-----------|
| `-r datei` | ROM (Voreinstellung `sparrow.rom`) |
| `-y datei` | Symboldatei des ROMs (Voreinstellung `sparrow.sym`) |
| `-n zahl` | Höchstzahl ausgeführter Befehle |
| `-v` | Ladeadresse, Einsprung und Befehlszahl anzeigen |
| `-t` | Bei einem Absturz die letzten Befehlsadressen zeigen |
| `-p` | Profil: Anzahl der ausgeführten Befehle je Adresse nach `specht.prof` |

Rückgabewerte: Wert des Programms, 124 = Befehlsgrenze erreicht,
125 = Datei nicht ladbar.

**Hinweis zum ROM:** Die ROM-Quellen lassen sich mit dem aktuellen BS9
nicht assemblieren (siehe [Abschnitt 12](#12-grenzen-und-bekannte-abweichungen)).
`tools/build_rom.sh` arbeitet deshalb auf einer Kopie und passt diese
an; das Ergebnis ist bytegleich mit einem ROM, das mit einer älteren
BS9-Version erzeugt wurde.

### Regressionstests

```
make test                 # tests/run_tests.sh
CTS=/pfad/zu/c-testsuite make test
```

`tests/run_tests.sh` übersetzt die Programme in `tests/c` (und die in
`tests/short` mit `--short`), lässt sie in Specht laufen und vergleicht
die Ausgabe. Mit Python und numpy werden zusätzlich zufällige
IEEE-Testvektoren für alle Gleitkommaoperationen (doppelte und, für
`--short`, einfache Genauigkeit) erzeugt und geprüft, mit Python zufällige Testvektoren für alle
`long long`-Operationen (geprüft gegen die Ganzzahlarithmetik von
Python). Mit `CTS` werden die C89- und C99-Tests der
[c-testsuite](https://github.com/c-testsuite/c-testsuite) ausgeführt:
208 von 218 bestehen (42 von 43 C99-Tests); die übrigen setzen
32-Bit-`int`, Dateien oder GNU-Erweiterungen (Anweisungsausdrücke)
voraus.

---

## 12. Grenzen und bekannte Abweichungen

* Kein Dateisystem in `stdio` (`fopen` liefert `NULL`).
* Anweisungsausdrücke `({...})` und andere GNU-Erweiterungen gibt es
  nicht.
* Die Arithmetik löst keine Gleitkomma-Ausnahmen aus (`<fenv.h>`), die
  Rundungsart lässt sich nicht ändern. Deshalb ist `__STDC_IEC_559__`
  nicht definiert, obwohl die Arithmetik selbst IEEE 754 folgt.
* `#pragma STDC ...` wird angenommen und ignoriert (`FP_CONTRACT` hat
  keine Wirkung, `fma` ist eine Bibliotheksfunktion).
* Locales: nur `"C"`; breite Zeichen über 255 lassen sich nicht in
  Multibyte-Zeichen umwandeln (`EILSEQ`).
* Höchstens 255 Argumente je Aufruf.
* BS9 erlaubt 8000 Symbole; ein Programm von etwa 20 KB braucht rund
  1000 Symbole.
* Die Gleitkomma-, `long long`- und Divisionsroutinen sind nicht
  reentrant (feste Arbeitsbereiche).
* `printf` gibt bei mehr als 17 signifikanten Stellen Nullen aus, statt
  die exakte Dezimaldarstellung der Binärzahl zu berechnen.

### Beobachtungen an BS9, ROM und Specht

Beim Entwickeln sind folgende Punkte aufgefallen:

* Das ROM (`software/ROM`) lässt sich mit dem aktuellen BS9 nicht mehr
  assemblieren:
  * `bios.as9` (Zeile 783 ff.) definiert `K_FLDA` … `K_LOAD` als Marken,
    `api.as9` (Zeile 91 ff.) dieselben Namen als Konstanten. Seit
    „Detect duplicate labels“ ist das ein Fehler, obwohl die Werte gleich sind.
  * `FCB` wird mit 16-Bit-Werten benutzt (z.B. `basic.as9` Zeile 569,
    `monitor.as9` Zeile 76). Seit „Align n,PC and FCB with lwasm“ ist
    das ein Fehler; mit `BYTE` entsteht derselbe Code.
* `software/asm/hello.as9` ruft das Makro mit `CALL    PUTS` auf; die
  neue Makrosyntax verlangt `CALL(PUTS)`.
* Specht: `DIVQ` setzt N und Z nach dem niederwertigen Byte von W
  (`Set_Byte_Flags`) und erkennt einen Überlauf des vorzeichenbehafteten
  Quotienten nicht. CC99 wertet diese Flags nicht aus.

---

## 13. Aufbau des Compilers

| Datei | Inhalt |
|-------|--------|
| `main.c` | Aufruf, Optionen, Bibliothek einlesen, BS9 starten |
| `tokenize.c` | Zerlegung in Tokens, Trigraphen, Zeilenfortsetzung |
| `preprocess.c` | Präprozessor (Makroexpansion mit Hidesets) |
| `parse.c` | Parser, Typprüfung, Konstantenauswertung, Initialisierer, VLA, Zerlegung komplexer Rechnungen |
| `type.c` | Typen und übliche arithmetische Umwandlungen |
| `codegen.c` | Codeerzeugung für den 6309, Peephole-Optimierer, Binden |
| `lib/` | C-Bibliothek (C) und Laufzeit (`runtime.as9`, `llong.as9`, `float.as9`, `sfloat.as9`) |
| `include/` | Header |
| `tools/spechtrun` | Testprogramm mit Specht |
| `tests/` | Regressionstests |

Der Aufbau von Tokenizer, Präprozessor und Parser folgt dem Muster von
*chibicc* (Rui Ueyama); Codeerzeugung, Bibliothek und Laufzeit sind
für den Sparrow09 geschrieben (CC9) und für C99 erweitert. Die Algorithmen der Gleitkommaroutinen
folgen *SoftFloat* (John R. Hauser).

CC99 ist gemeinfrei (Unlicense, siehe `LICENSE`).
