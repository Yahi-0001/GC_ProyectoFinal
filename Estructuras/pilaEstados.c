#include "pilaEstados.h"

/* limpia la pila y establece su estado base */
void iniciarPila(PilaEstados *pila,EstadoJuego inicial)
{
	pila->cantidad=0;
	apilarEstado(pila,inicial);
}

/* inserta un estado en la cima si hay espacio */
int apilarEstado(PilaEstados *pila,EstadoJuego estado)
{
	if(pila->cantidad>=CAPACIDAD_PILA || estado==ESTADO_VACIO) return 0;
	pila->datos[pila->cantidad++]=estado;
	return 1;
}

/* retira el ultimo estado insertado: LIFO */
EstadoJuego desapilarEstado(PilaEstados *pila)
{
	if(pila->cantidad==0) return ESTADO_VACIO;
	return pila->datos[--pila->cantidad];
}

/* consulta la cima sin retirar el estado */
EstadoJuego cimaEstado(const PilaEstados *pila)
{
	return pila->cantidad ? pila->datos[pila->cantidad-1] : ESTADO_VACIO;
}

/* devuelve el estado que esta debajo de la pausa */
EstadoJuego estadoSinPausa(const PilaEstados *pila)
{
	int i=pila->cantidad-1;
	if(i>=0 && pila->datos[i]==ESTADO_PAUSA) i--;
	return i>=0 ? pila->datos[i] : ESTADO_VACIO;
}

int pilaEnPausa(const PilaEstados *pila)
{
	return cimaEstado(pila)==ESTADO_PAUSA;
}

/* recupera exactamente el estado anterior */
void reanudarPila(PilaEstados *pila)
{
	if(pilaEnPausa(pila)) desapilarEstado(pila);
}

/* P inserta o retira la pausa sin perder el estado anterior */
void alternarPausa(PilaEstados *pila)
{
	if(pilaEnPausa(pila)) reanudarPila(pila);
	else if(cimaEstado(pila)!=ESTADO_VACIO) apilarEstado(pila,ESTADO_PAUSA);
}
