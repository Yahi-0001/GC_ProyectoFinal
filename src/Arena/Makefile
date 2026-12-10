CC = gcc
include ../Motor/yah.mk
CFLAGS = -Wall -std=c11
LIBS = -lfreeglut -lopengl32 -lglu32 -lm
TARGET = Arena.exe
VILLANO ?= ../Personajes/Villano
HISTORIA = ../Historia
SRCS = ../Interfaz/menu.c ../Interfaz/menuDibujo.c ../Graficos/graficos.c ../Graficos/texturas.c ../Estructuras/pilaEstados.c ../Estructuras/colaCinematicas.c ../Motor/motorJuego.c $(YAH_CORE) $(HISTORIA)/historia.c $(HISTORIA)/caraHumana.c $(HISTORIA)/arqueologoHistoria.c main.c arena.c combate.c villanoArena.c $(VILLANO)/Rostro.c $(VILLANO)/Grafo.c $(VILLANO)/Textura.c
HDRS = ../Interfaz/menu.h ../Graficos/graficos.h ../Graficos/texturas.h ../Estructuras/pilaEstados.h ../Estructuras/colaCinematicas.h ../Motor/motorJuego.h $(YAH_HEADERS) $(HISTORIA)/historia.h $(HISTORIA)/caraHumana.h $(HISTORIA)/arqueologoHistoria.h arena.h combate.h villanoArena.h $(VILLANO)/Rostro.h $(VILLANO)/Grafo.h $(VILLANO)/Textura.h

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) $(YAH_CPPFLAGS) -I$(VILLANO) -DRUTA_COORDENADAS='"../../assets/Modelos/coordenadas.txt"' $(SRCS) -o $(TARGET) $(LIBS)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
