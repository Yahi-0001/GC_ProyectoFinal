
#include <stddef.h>
#include "acertijos.h"
#include "laberinto.h"

/* arbol de decision */
static NodoAcertijo nodos[16];
static NodoAcertijo *nodoActual;
static int nodosUsados, tipoActual, nivelActual, paso;
static int resueltos[4];

/* lista enlazada de reliquias */
static Reliquia reliquias[3];
static Reliquia *inventario;

/* reinicia los acertijos y el inventario al iniciar un nivel */
void iniciarAcertijos(int nivel)
{
	nivelActual = nivel;
	nodoActual = NULL;
	tipoActual = 0;
	nodosUsados = 0;
	paso = 0;
	inventario = NULL;

	for(int i = 0; i < 4; i++)
	{
		resueltos[i] = 0;
	}
}

/* devuelve 1 si el acertijo indicado ya fue resuelto y 0 en caso contrario */
int acertijoResuelto(int tipo)
{
	return tipo >= SIMBOLOS && tipo <= ALTAR && resueltos[tipo-SIMBOLOS];
}

/* cuenta los acertijos que el jugador ha completado */
int totalResueltos(void)
{
	return resueltos[0]+resueltos[1]+resueltos[2]+resueltos[3];
}

/* reserva un nodo del arreglo de nodos y deja sus tres hijos vacios */
static NodoAcertijo *crearNodo(int resultado)
{
	NodoAcertijo *nodo = &nodos[nodosUsados++];
	nodo->resultado = resultado;

	for(int i = 0; i < 3; i++)
	{
		nodo->hijos[i] = NULL;
	}

	return nodo;
}

/* construye recursivamente el arbol de decision */
/* 0 indica pregunta, 1 acierto final y -1 error */
static NodoAcertijo *crearArbol(const int *secuencia,int cantidad,int indice)
{
	if(indice == cantidad)
	{
		return crearNodo(1);
	}

	NodoAcertijo *nodo = crearNodo(0);

	for(int i = 0; i < 3; i++)
	{
		if(i == secuencia[indice])
		{
			nodo->hijos[i] = crearArbol(secuencia,cantidad,indice+1);
		}
		else
		{
			nodo->hijos[i] = crearNodo(-1);
		}
	}

	return nodo;
}

/* recorre la lista enlazada para contar las reliquias del inventario */
int cantidadReliquias(void)
{
	int cantidad = 0;
	Reliquia *aux = inventario;

	while(aux != NULL)
	{
		cantidad++;
		aux = aux->siguiente;
	}

	return cantidad;
}

/* agrega una reliquia al inicio de la lista enlazada si aun no hay tres */
int agregarReliquia(void)
{
	int cantidad = cantidadReliquias();

	if(cantidad >= 3)
	{
		return 0;
	}

	Reliquia *nueva = &reliquias[cantidad];

	nueva->id = cantidad+1;
	nueva->siguiente = inventario;
	inventario = nueva;

	return 1;
}

/* selecciona el acertijo y construye su arbol */
/* el altar se resuelve al reunir las tres reliquias */
int abrirAcertijo(int tipo)
{
	if(tipo < SIMBOLOS || tipo > ALTAR || acertijoResuelto(tipo))
	{
		return 0;
	}

	if(tipo == ALTAR)
	{
		if(cantidadReliquias() == 3)
		{
			resueltos[ALTAR-SIMBOLOS] = 1;

			return 2;
		}

		return -1;
	}

	int simbolos0[] = {0,1,2};
	int simbolos1[] = {2,0,1};
	int inscripcion[] = {nivelActual == 0 ? 0 : 1};
	int palancas[] = {2,0,1};

	nodosUsados = 0;
	paso = 0;
	tipoActual = tipo;

	if(tipo == SIMBOLOS)
	{
		nodoActual = crearArbol(nivelActual == 0 ? simbolos0 : simbolos1,3,0);
	}
	else if(tipo == INSCRIPCION)
	{
		nodoActual = crearArbol(inscripcion,1,0);
	}
	else
	{
		nodoActual = crearArbol(palancas,3,0);
	}

	return 1;
}

/* avanza por el hijo correspondiente a la respuesta y reinicia el arbol si hay un error */
int responderAcertijo(int opcion)
{
	if(nodoActual == NULL || opcion < 1 || opcion > 3)
	{
		return 0;
	}

	nodoActual = nodoActual->hijos[opcion-1];
	paso++;

	int resultado = nodoActual->resultado;

	if(resultado == 1)
	{
		resueltos[tipoActual-SIMBOLOS] = 1;
		nodoActual = NULL;
	}
	else if(resultado == -1)
	{
		abrirAcertijo(tipoActual);
	}

	return resultado;
}

/* devuelve el titulo del acertijo activo para mostrarlo en pantalla */
const char *tituloAcertijo(void)
{
	if(tipoActual == SIMBOLOS)
	{
		return "Acertijo de simbolos";
	}

	if(tipoActual == INSCRIPCION)
	{
		return "Acertijo de inscripciones";
	}

	return "Acertijo de palancas";
}

/* devuelve la pregunta o pista correspondiente al acertijo y al nivel actual */
const char *preguntaAcertijo(void)
{
	if(tipoActual == SIMBOLOS)
	{
		return nivelActual == 0 ? "Orden: Sol, Luna, Estrella." : "Pista: la estrella anuncia el sol y este cede a la luna.";
	}

	if(tipoActual == INSCRIPCION)
	{
		return nivelActual == 0 ? "Tengo ciudades sin casas y rios sin agua. Que soy?" : "Cuanto mas me quitas, mas grande me hago. Que soy?";
	}

	return "Pista: activa derecha, izquierda y centro, en ese orden.";
}

/* devuelve el texto de la opcion indicada por su indice de 0 a 2 */
const char *opcionAcertijo(int opcion)
{
	static const char *simbolos[] = {"1 - Sol","2 - Luna","3 - Estrella"};

	static const char *pregunta0[] = {"1 - Un mapa","2 - Un reloj","3 - Una llave"};

	static const char *pregunta1[] = {"1 - Una sombra","2 - Un agujero","3 - Una piedra"};

	static const char *palancas[] = {"1 - Izquierda","2 - Centro","3 - Derecha"};

	if(opcion < 0 || opcion > 2)
	{
		return "";
	}

	if(tipoActual == SIMBOLOS)
	{
		return simbolos[opcion];
	}

	if(tipoActual == INSCRIPCION)
	{
		return nivelActual == 0 ? pregunta0[opcion] : pregunta1[opcion];
	}

	return palancas[opcion];
}

/* cierra el acertijo dejando de apuntar al nodo actual del arbol */
void cerrarAcertijo(void)
{
	nodoActual = NULL;
}

/* devuelve la cantidad de respuestas consecutivas del intento actual */
int pasoAcertijo(void)
{
	return paso;
}
