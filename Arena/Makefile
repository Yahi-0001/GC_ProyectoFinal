CC = gcc
CFLAGS = -Wall -std=c11
LIBS = -lfreeglut -lopengl32 -lglu32 -lm
TARGET = Arena.exe
VILLANO ?= ../Personajes/Villano
HISTORIA = ../Historia
SRCS = $(HISTORIA)/historia.c $(HISTORIA)/caraHumana.c $(HISTORIA)/arqueologoHistoria.c main.c arena.c combate.c villanoArena.c $(VILLANO)/Rostro.c $(VILLANO)/Grafo.c $(VILLANO)/Textura.c
HDRS = $(HISTORIA)/historia.h $(HISTORIA)/caraHumana.h $(HISTORIA)/arqueologoHistoria.h arena.h combate.h villanoArena.h $(VILLANO)/Rostro.h $(VILLANO)/Grafo.h $(VILLANO)/Textura.h

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -I$(VILLANO) -DRUTA_COORDENADAS='"$(VILLANO)/coordenadas.txt"' $(SRCS) -o $(TARGET) $(LIBS)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
