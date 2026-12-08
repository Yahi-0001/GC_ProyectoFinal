CC = gcc
CFLAGS = -Wall -std=c11
LIBS = -lfreeglut -lopengl32 -lglu32 -lm
TARGET = Laberinto.exe
VILLANO = ../Personajes/Villano
ARENA = ../Arena
HISTORIA = ../Historia
SRCS = $(HISTORIA)/historia.c $(HISTORIA)/caraHumana.c $(HISTORIA)/arqueologoHistoria.c main.c laberinto.c acertijos.c bancoAcertijos.c cinematicas.c $(ARENA)/villanoArena.c $(ARENA)/arena.c $(ARENA)/combate.c $(VILLANO)/Rostro.c $(VILLANO)/Grafo.c $(VILLANO)/Textura.c
HDRS = $(HISTORIA)/historia.h $(HISTORIA)/caraHumana.h $(HISTORIA)/arqueologoHistoria.h laberinto.h acertijos.h bancoAcertijos.h cinematicas.h $(ARENA)/villanoArena.h $(ARENA)/arena.h $(ARENA)/combate.h $(VILLANO)/Rostro.h $(VILLANO)/Grafo.h $(VILLANO)/Textura.h

.PHONY: all run clean arena

all: $(TARGET)

$(TARGET): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -I$(VILLANO) -DRUTA_COORDENADAS='"$(VILLANO)/coordenadas.txt"' $(SRCS) -o $(TARGET) $(LIBS)

arena:
	$(MAKE) -C $(ARENA) all

run: all arena
	./$(TARGET)

clean:
	rm -f $(TARGET)
