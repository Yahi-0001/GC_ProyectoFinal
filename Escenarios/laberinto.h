#ifndef LABERINTO_H
#define LABERINTO_H

#define MAX_FILAS 15
#define MAX_COLUMNAS 15
#define TAM_CELDA 3.0f

typedef enum
{
	PASILLO = 0,
	PARED = 1,
	ENTRADA = 2,
	SALIDA = 3,
	PREGUNTA = 4,
	INSCRIPCION = 5,
	PALANCAS = 6,
	ALTAR = 7,
	RELIQUIA = 8,
	INICIO_VILLANO = 9
} tipoCelda;

typedef struct
{
	int nivel, filas, columnas;
	int mapa[MAX_FILAS][MAX_COLUMNAS];
	int totalAcertijos;
	float jugadorX, jugadorZ;
	float villanoX, villanoZ;
	int objetivoFila, objetivoColumna;
	float tiempoGracia;
} Laberinto;

/* carga la matriz del nivel y establece las posiciones iniciales del jugador y del villano */
void cargarNivel(Laberinto *laberinto,int nivel);

/* calcula la coordenada del centro de una celda del mapa */
float centroCelda(int indice);

/* convierte las coordenadas del escenario en una fila y una columna para consultar la celda */
int celdaActual(const Laberinto *laberinto,float x,float z);

/* verifica que la celda este dentro del mapa y que no sea una pared ni una salida cerrada */
int celdaLibre(const Laberinto *laberinto,int fila,int columna,int salidaAbierta);

/* mueve al jugador por separado en los ejes x y z si no hay una colision */
void moverJugador(Laberinto *laberinto,float desplazamientoX,float desplazamientoZ,int salidaAbierta);

/* mueve al villano hacia el jugador siguiendo los centros de las celdas libres despues del tiempo de ventaja */
void moverVillano(Laberinto *laberinto,float delta,int salidaAbierta);

/* comprueba si termino el tiempo de ventaja y si el villano esta lo suficientemente cerca del jugador */
int jugadorAlcanzado(const Laberinto *laberinto);

/* elimina la reliquia de la matriz cuando el jugador ya la guardo en el inventario */
void recogerReliquiaMapa(Laberinto *laberinto);

#endif
