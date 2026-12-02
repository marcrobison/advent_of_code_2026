BUILDDIR=build
COMMON=../common/common.c
CFLAGS=-I../common

run:
	mkdir -p $(BUILDDIR)
	gcc $(CFLAGS) $(COMMON) main.c -o $(BUILDDIR)/prog && $(BUILDDIR)/prog

clean:
	rm -rf build
