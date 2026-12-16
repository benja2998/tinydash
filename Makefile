CFLAGS :=
LIBDIR ?= $(PWD)/lib/
INSTDIR ?= /usr/local/bin
SHELL := /bin/bash

build: main.c format lib/librenderer.so
	clang -o main *.c -Wextra -Wall -Werror -pedantic -O3 -march=native -L$(LIBDIR) -lrenderer $(CFLAGS)
	./gen_tags

lib/librenderer.so: lib/renderer.c
	clang -c -o lib/librenderer.so lib/renderer.c -fPIC -Wall -Wextra -Werror -pedantic -O3 -march=native $(CFLAGS)

format:
	find -type f -name "*.[ch]" -exec clang-format -i {} \;

install: main
	ln -sf "$(CURDIR)/main" $(INSTDIR)/tinydash

clean:
	rm -fv main lib/librenderer.so
