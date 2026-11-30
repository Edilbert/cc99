# cc99 - C99 compiler for the Sparrow09 (Hitachi 6309)
#
#   make                 build cc99
#   make install         install to $(PREFIX)/bin and $(PREFIX)/lib/cc99
#   make test            run the regression tests (needs spechtrun, ROM)
#   make WIN=y           cross compile cc99.exe with MinGW

PREFIX ?= /usr/local
CC     ?= cc
CFLAGS ?= -O2 -g -std=gnu99 -Wall -Wno-unused-function -Wno-format-truncation

ifeq ($(WIN),y)
   CC  = x86_64-w64-mingw32-gcc
   EXT = .exe
endif

OBJS = main.o util.o tokenize.o preprocess.o type.o parse.o codegen.o

cc99$(EXT): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

$(OBJS): cc99.h

install: cc99$(EXT)
	install -d $(PREFIX)/bin $(PREFIX)/lib/cc99/lib $(PREFIX)/lib/cc99/include
	install cc99$(EXT) $(PREFIX)/bin
	install -m 644 lib/*.c lib/*.as9 $(PREFIX)/lib/cc99/lib
	install -m 644 include/*.h $(PREFIX)/lib/cc99/include

test: cc99$(EXT)
	cd tests && ./run_tests.sh

clean:
	rm -f cc99 cc99.exe $(OBJS)

.PHONY: install test clean
