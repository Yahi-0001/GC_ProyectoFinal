#ifndef ACERTIJOS_H
#define ACERTIJOS_H

typedef struct NodoAcertijo
{
	int resultado;
	struct NodoAcertijo *hijos[3];
} NodoAcertijo;

typedef struct Reliquia
{
	int id;
	struct Reliquia *siguiente;
} Reliquia;

/* reinicia los acertijos y el inventario al iniciar un nivel */
void iniciarAcertijos(int nivel);

/* devuelve 1 si el acertijo indicado ya fue resuelto y 0 en caso contrario */
int acertijoResuelto(int tipo);

/* cuenta los acertijos que el jugador ha completado */
int totalResueltos(void);

/* selecciona el acertijo y construye su arbol; el altar requiere tres reliquias */
int abrirAcertijo(int tipo);

/* avanza por el hijo correspondiente a la respuesta y reinicia el arbol si hay un error */
int responderAcertijo(int opcion);

/* devuelve la pregunta o pista correspondiente al acertijo y al nivel actual */
const char *preguntaAcertijo(void);

/* devuelve el texto de la opcion indicada por su indice de 0 a 2 */
const char *opcionAcertijo(int opcion);

/* devuelve el titulo del acertijo activo para mostrarlo en pantalla */
const char *tituloAcertijo(void);

/* recorre la lista enlazada para contar las reliquias del inventario */
int cantidadReliquias(void);

/* devuelve la cantidad de respuestas consecutivas del intento actual */
int pasoAcertijo(void);

/* agrega una reliquia al inicio de la lista enlazada si aun no hay tres */
int agregarReliquia(void);

/* cierra el acertijo dejando de apuntar al nodo actual del arbol */
void cerrarAcertijo(void);

#endif
