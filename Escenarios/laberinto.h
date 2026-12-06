
#ifndef LABERINTO_H
#define LABERINTO_H

/* dimensiones maximas del laberinto */
#define MAX_FILAS 15
#define MAX_COLUMNAS 15
#define TAM_CELDA 3.0f

/* tipos de celdas que puede tener la matriz del laberinto */
typedef enum
{
	PASILLO = 0,
	PARED = 1,
	ENTRADA = 2,
	SALIDA = 3,
	SIMBOLOS = 4,
	INSCRIPCION = 5,
	PALANCAS = 6,
	ALTAR = 7,
	RELIQUIA = 8,
	INICIO_VILLANO = 9

} tipoCelda;

/* estructura que almacena los datos del laberinto, jugador y villano */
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

/* carga la matriz del nivel y las posiciones iniciales */
void cargarNivel(Laberinto *laberinto, int nivel);

/* calcula el centro de una celda */
float centroCelda(int indice);

/* obtiene el tipo de celda mediante las coordenadas x y z */
int celdaActual(const Laberinto *laberinto, float x, float z);

/* verifica si una celda se encuentra libre */
int celdaLibre(const Laberinto *laberinto, int fila, int columna, int salidaAbierta);

/* desplazamiento y colisiones del jugador */
void moverJugador(Laberinto *laberinto, float desplazamientoX, float desplazamientoZ, int salidaAbierta);

/* desplazamiento del villano para perseguir al jugador */
void moverVillano(Laberinto *laberinto, float delta, int salidaAbierta);

/* verifica si el villano alcanzo al jugador */
int jugadorAlcanzado(const Laberinto *laberinto);

/* elimina la reliquia de la matriz del laberinto */
void recogerReliquiaMapa(Laberinto *laberinto);

#endif
