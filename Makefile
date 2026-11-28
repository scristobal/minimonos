SOURCES = src/*.c src/engine/*.c src/game/*.c
# compile_flags.txt holds the flags, for this Makefile and for clangd
CFLAGS = -O2 $(shell cat compile_flags.txt) $(shell pkg-config --cflags sdl3)
LDLIBS = $(shell pkg-config --libs sdl3) -lm

minimonos: $(SOURCES) src/*.h compile_flags.txt
	$(CC) $(CFLAGS) $(SOURCES) -o $@ $(LDLIBS)

clean:
	rm -f minimonos
