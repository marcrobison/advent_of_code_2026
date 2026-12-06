BUILDDIR=build
COMMON=../common/common.c
CFLAGS=-I../common -g
LFLAGS=-lm

run:
	mkdir -p $(BUILDDIR)
	gcc $(CFLAGS) $(COMMON) main.c $(LFLAGS) -o $(BUILDDIR)/prog && $(BUILDDIR)/prog

clean:
	rm -rf build
