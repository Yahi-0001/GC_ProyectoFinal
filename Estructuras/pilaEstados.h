#ifndef PILA_ESTADOS_H
#define PILA_ESTADOS_H

#define CAPACIDAD_PILA 8

typedef enum
{
	ESTADO_VACIO, ESTADO_MENU, ESTADO_LABERINTO, ESTADO_CINEMATICA,
	ESTADO_ARENA, ESTADO_VICTORIA, ESTADO_DERROTA, ESTADO_PAUSA
} EstadoJuego;

typedef struct
{
	EstadoJuego datos[CAPACIDAD_PILA];
	int cantidad;
} PilaEstados;

void iniciarPila(PilaEstados *pila,EstadoJuego inicial);
int apilarEstado(PilaEstados *pila,EstadoJuego estado);
EstadoJuego desapilarEstado(PilaEstados *pila);
EstadoJuego cimaEstado(const PilaEstados *pila);
EstadoJuego estadoSinPausa(const PilaEstados *pila);
int pilaEnPausa(const PilaEstados *pila);
void alternarPausa(PilaEstados *pila);
void reanudarPila(PilaEstados *pila);
#endif
