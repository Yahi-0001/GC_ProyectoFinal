CC = gcc
CFLAGS = -std=c11 -Wall -Wextra
LIBS = -lfreeglut -lopengl32 -lglu32 -lm
.PHONY: test test-gl clean

test: pruebaTexturas.exe
	./pruebaTexturas.exe

pruebaTexturas.exe: pruebaTexturas.c texturas.c texturas.h
	$(CC) $(CFLAGS) pruebaTexturas.c texturas.c -o $@

test-gl: pruebaGraficos.exe
	./pruebaGraficos.exe

pruebaGraficos.exe: pruebaGraficos.c graficos.c texturas.c graficos.h texturas.h
	$(CC) $(CFLAGS) pruebaGraficos.c graficos.c texturas.c -o $@ $(LIBS)

clean:
	rm -f pruebaTexturas.exe pruebaGraficos.exe
