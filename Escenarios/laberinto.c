#include <math.h>
#include <string.h>
#include "laberinto.h"
#include "acertijos.h"

/* nivel 0 de la demostracion */
static const char *nivel0[] = {
	"11111111111",
	"19020040001",
	"11111111101",
	"10000000501",
	"10111111111",
	"10003111111",
	"11111111111"
};

/* nivel 1 */
static const char *nivel1[] = {
	"111111111111111",
	"192000004000001",
	"111111111111101",
	"100000500008001",
	"101111111111111",
	"100800000000001",
	"111111111111101",
	"100000000600001",
	"101111111111111",
	"100000000008001",
	"111111111111101",
	"100007000000001",
	"101111111111111",
	"100000000000031",
	"111111111111111"
};

/* calcular la coordenada del centro de una celda del mapa */
float centroCelda(int indice)
{
	return (indice + 0.5f) * TAM_CELDA;
}

/* cargar la matriz del nivel y ver las posiciones iniciales del jugador y del villano */
void cargarNivel(Laberinto *laberinto, int nivel)
{
	const char **mapa = nivel == 0 ? nivel0 : nivel1;
	memset(laberinto, 0, sizeof(*laberinto)); /* escribe el mismo valor byte por byte en un espacio de memoria */
	laberinto->nivel = nivel == 0 ? 0 : 1;
	laberinto->filas = nivel == 0 ? 7 : 15;
	laberinto->columnas = nivel == 0 ? 11 : 15;
	laberinto->totalAcertijos = nivel == 0 ? 2 : 4;
	laberinto->tiempoGracia = nivel == 0 ? 3.0f : 2.0f;
	laberinto->objetivoFila = -1;
	laberinto->objetivoColumna = -1;

	for(int i = 0; i < laberinto->filas; i++)
	{
		for(int j = 0; j < laberinto->columnas; j++)
		{
			laberinto->mapa[i][j] = mapa[i][j] - '0';

			if(laberinto->mapa[i][j] == ENTRADA)
			{
				laberinto->jugadorX = centroCelda(j);
				laberinto->jugadorZ = centroCelda(i);
			}

			if(laberinto->mapa[i][j] == INICIO_VILLANO)
			{
				laberinto->villanoX = centroCelda(j);
				laberinto->villanoZ = centroCelda(i);
				laberinto->mapa[i][j] = PASILLO;
			}
		}
	}
}

/* convertimos las coordenadas del escenario en una fila y una columna */
int celdaActual(const Laberinto *laberinto, float x, float z)
{
	int fila = (int)floorf(z/TAM_CELDA);
	int columna = (int)floorf(x/TAM_CELDA);

	if(fila < 0 || fila >= laberinto->filas || columna < 0 || columna >= laberinto->columnas)
	{
		return PARED;
	}

	return laberinto->mapa[fila][columna];
}

/* verifica que la celda este dentro del mapa y que no sea una pared ni una salida cerrada */
int celdaLibre(const Laberinto *laberinto,int fila,int columna,int salidaAbierta)
{
	if(fila < 0 || fila >= laberinto->filas || columna < 0 || columna >= laberinto->columnas)
	{
		return 0;
	}

	int celda = laberinto->mapa[fila][columna];
	if(celda >= PREGUNTA && celda <= ALTAR)
	{
		return acertijoResuelto(celda);
	}
	return celda != PARED && (celda != SALIDA || salidaAbierta);
}

/* revisar las esquinas para que no parezca que estamos atravesando paredes */
static int posicionLibre(const Laberinto *laberinto,float x,float z,int salidaAbierta)
{
	float radio = 0.28f;

	for(int i = -1; i <= 1; i += 2)
	{
		for(int j = -1; j <= 1; j += 2)
		{
			int fila = (int)floorf((z+i*radio)/TAM_CELDA);
			int columna = (int)floorf((x+j*radio)/TAM_CELDA);

			if(!celdaLibre(laberinto,fila,columna,salidaAbierta))
			{
				return 0;
			}
		}
	}

	return 1;
}

/* mueve al jugador por separado en los ejes x y z si no hay una colision */
void moverJugador(Laberinto *laberinto,float desplazamientoX,float desplazamientoZ,int salidaAbierta)
{
	if(posicionLibre(laberinto,laberinto->jugadorX+desplazamientoX,laberinto->jugadorZ,salidaAbierta))
	{
		laberinto->jugadorX += desplazamientoX;
	}

	if(posicionLibre(laberinto,laberinto->jugadorX,laberinto->jugadorZ+desplazamientoZ,salidaAbierta))
	{
		laberinto->jugadorZ += desplazamientoZ;
	}
}

/* utiliza una cola y la busqueda en anchura (BFS) desde el jugador para elegir la siguiente celda del villano */
static int buscarRuta(Laberinto *laberinto,int salidaAbierta)
{
	int distancia[MAX_FILAS][MAX_COLUMNAS];
	int cola[MAX_FILAS*MAX_COLUMNAS][2];
	int direcciones[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};
	int inicio = 0, fin = 0;
	int filaJugador = (int)(laberinto->jugadorZ/TAM_CELDA);
	int columnaJugador = (int)(laberinto->jugadorX/TAM_CELDA);
	int filaVillano = (int)(laberinto->villanoZ/TAM_CELDA);
	int columnaVillano = (int)(laberinto->villanoX/TAM_CELDA);

	for(int i = 0; i < laberinto->filas; i++)
	{
		for(int j = 0; j < laberinto->columnas; j++)
		{
			distancia[i][j] = -1;
		}
	}

	/* la busqueda empieza desde el jugador */
	distancia[filaJugador][columnaJugador] = 0;
	cola[fin][0] = filaJugador;
	cola[fin++][1] = columnaJugador;

	while(inicio < fin)
	{
		int fila = cola[inicio][0];
		int columna = cola[inicio++][1];

		for(int i = 0; i < 4; i++)
		{
			int nuevaFila = fila+direcciones[i][0];
			int nuevaColumna = columna+direcciones[i][1];

			if(celdaLibre(laberinto,nuevaFila,nuevaColumna,salidaAbierta) && distancia[nuevaFila][nuevaColumna] == -1)
			{
				distancia[nuevaFila][nuevaColumna] = distancia[fila][columna]+1;
				cola[fin][0] = nuevaFila;
				cola[fin++][1] = nuevaColumna;
			}
		}
	}

	if(distancia[filaVillano][columnaVillano] <= 0)
	{
		return distancia[filaVillano][columnaVillano] == 0 ? 2 : 0;
	}

	/* elegir el vecino mas cercano al jugador */
	for(int i = 0; i < 4; i++)
	{
		int nuevaFila = filaVillano+direcciones[i][0];
		int nuevaColumna = columnaVillano+direcciones[i][1];

		if(celdaLibre(laberinto,nuevaFila,nuevaColumna,salidaAbierta) && distancia[nuevaFila][nuevaColumna] == distancia[filaVillano][columnaVillano]-1)
		{
			laberinto->objetivoFila = nuevaFila;
			laberinto->objetivoColumna = nuevaColumna;
			return 1;
		}
	}

	return 0;
}

/* mueve al villano hacia el jugador siguiendo los centros de las celdas libres despues del tiempo de ventaja */
void moverVillano(Laberinto *laberinto,float delta,int salidaAbierta)
{
	if(laberinto->tiempoGracia > 0)
	{
		laberinto->tiempoGracia -= delta;
		return;
	}

	float x,z;
	float velocidad = laberinto->nivel == 0 ? 0.35f : 0.65f;

	if(laberinto->objetivoFila == -1)
	{
		/* centrar al villano antes de cambiar de pasillo */
		int fila = (int)(laberinto->villanoZ/TAM_CELDA);
		int columna = (int)(laberinto->villanoX/TAM_CELDA);
		int mismaCelda = fila == (int)(laberinto->jugadorZ/TAM_CELDA) && columna == (int)(laberinto->jugadorX/TAM_CELDA);

		if(mismaCelda)
		{
			x = laberinto->jugadorX;
			z = laberinto->jugadorZ;
		}
		else
		{
			float centroX = centroCelda(columna);
			float centroZ = centroCelda(fila);

			if(hypotf(centroX-laberinto->villanoX,centroZ-laberinto->villanoZ) > 0.001f)
			{
				laberinto->objetivoFila = fila;
				laberinto->objetivoColumna = columna;
			}
			else if(buscarRuta(laberinto,salidaAbierta) != 1)
			{
				return;
			}

			x = centroCelda(laberinto->objetivoColumna);
			z = centroCelda(laberinto->objetivoFila);
		}
	}
	else
	{
		x = centroCelda(laberinto->objetivoColumna);
		z = centroCelda(laberinto->objetivoFila);
	}

	float desplazamientoX = x-laberinto->villanoX;
	float desplazamientoZ = z-laberinto->villanoZ;
	float distancia = hypotf(desplazamientoX,desplazamientoZ);
	float paso = velocidad*delta;

	if(distancia <= paso)
	{
		laberinto->villanoX = x;
		laberinto->villanoZ = z;
		laberinto->objetivoFila = -1;
		laberinto->objetivoColumna = -1;
	}
	else
	{
		laberinto->villanoX += desplazamientoX/distancia*paso;
		laberinto->villanoZ += desplazamientoZ/distancia*paso;
	}
}

/* comprueba si termino el tiempo de ventaja y si el villano esta lo suficientemente cerca del jugador */
int jugadorAlcanzado(const Laberinto *laberinto)
{
	return laberinto->tiempoGracia <= 0 && hypotf(laberinto->jugadorX-laberinto->villanoX,laberinto->jugadorZ-laberinto->villanoZ) < 0.75f;
}

/* elimina la reliquia de la matriz cuando el jugador ya la guardo en el inventario */
void recogerReliquiaMapa(Laberinto *laberinto)
{
	int fila = (int)(laberinto->jugadorZ/TAM_CELDA);
	int columna = (int)(laberinto->jugadorX/TAM_CELDA);

	if(laberinto->mapa[fila][columna] == RELIQUIA)
	{
		laberinto->mapa[fila][columna] = PASILLO;
	}
}
