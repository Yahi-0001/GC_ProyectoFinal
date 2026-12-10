CC = gcc
CFLAGS = -Wall -Wextra -std=c11
.PHONY: test clean
test: pruebaMenu.exe
	./pruebaMenu.exe
pruebaMenu.exe: pruebaMenu.c menu.c menu.h ../Estructuras/pilaEstados.c ../Estructuras/pilaEstados.h ../Estructuras/colaCinematicas.c ../Estructuras/colaCinematicas.h
	$(CC) $(CFLAGS) pruebaMenu.c menu.c ../Estructuras/pilaEstados.c ../Estructuras/colaCinematicas.c -o $@ -lm
clean:
	rm -f pruebaMenu.exe
