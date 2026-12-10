CC = gcc
include ../Motor/yah.mk
CFLAGS = -Wall -std=c11
LIBS = -lfreeglut -lopengl32 -lglu32 -lm
TARGET = Laberinto.exe
VILLANO = ../Personajes/Villano
ARENA = ../Arena
HISTORIA = ../Historia
SRCS = ../Interfaz/menu.c ../Interfaz/menuDibujo.c ../Graficos/graficos.c ../Graficos/texturas.c ../Estructuras/pilaEstados.c ../Estructuras/colaCinematicas.c ../Motor/motorJuego.c $(YAH_CORE) $(HISTORIA)/historia.c $(HISTORIA)/caraHumana.c $(HISTORIA)/arqueologoHistoria.c main.c camaraJugador.c laberinto.c acertijos.c bancoAcertijos.c cinematicas.c $(ARENA)/villanoArena.c $(ARENA)/arena.c $(ARENA)/combate.c $(VILLANO)/Rostro.c $(VILLANO)/Grafo.c $(VILLANO)/Textura.c
HDRS = ../Interfaz/menu.h ../Graficos/graficos.h ../Graficos/texturas.h ../Estructuras/pilaEstados.h ../Estructuras/colaCinematicas.h ../Motor/motorJuego.h $(YAH_HEADERS) $(HISTORIA)/historia.h $(HISTORIA)/caraHumana.h $(HISTORIA)/arqueologoHistoria.h camaraJugador.h laberinto.h acertijos.h bancoAcertijos.h cinematicas.h $(ARENA)/villanoArena.h $(ARENA)/arena.h $(ARENA)/combate.h $(VILLANO)/Rostro.h $(VILLANO)/Grafo.h $(VILLANO)/Textura.h

.PHONY: all run clean arena

all: $(TARGET)

$(TARGET): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) $(YAH_CPPFLAGS) -I$(VILLANO) -DRUTA_COORDENADAS='"../../assets/Modelos/coordenadas.txt"' $(SRCS) -o $(TARGET) $(LIBS)

arena:
	$(MAKE) -C $(ARENA) all

run: all arena
	./$(TARGET)

clean:
	rm -f $(TARGET) pruebaPersecucion.exe pruebaCamara.exe

# comprueba la persecucion real sin abrir una ventana grafica
.PHONY: test-persecucion
test-persecucion: pruebaPersecucion.exe
	./pruebaPersecucion.exe

pruebaPersecucion.exe: pruebaPersecucion.c laberinto.c laberinto.h acertijos.c bancoAcertijos.c ../Motor/motorJuego.c $(YAH_CORE) $(YAH_HEADERS)
	$(CC) $(CFLAGS) $(YAH_CPPFLAGS) pruebaPersecucion.c laberinto.c acertijos.c bancoAcertijos.c ../Motor/motorJuego.c $(YAH_CORE) -o $@ -lm

# prueba la geometria de la camara sin depender de OpenGL ni del motor
.PHONY: test-camara
test-camara: pruebaCamara.exe
	./pruebaCamara.exe

pruebaCamara.exe: pruebaCamara.c camaraJugador.c camaraJugador.h laberinto.h
	$(CC) $(CFLAGS) pruebaCamara.c camaraJugador.c -o $@ -lm
