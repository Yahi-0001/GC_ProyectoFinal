#include <assert.h>
#include <stdio.h>
#include <math.h>
#include "pilaEstados.h"
#include "colaCinematicas.h"

int main(void)
{
	PilaEstados pila;
	ColaCinematicas cola;
	iniciarPila(&pila,ESTADO_MENU);
	assert(apilarEstado(&pila,ESTADO_LABERINTO));
	assert(apilarEstado(&pila,ESTADO_CINEMATICA));
	alternarPausa(&pila);
	assert(cimaEstado(&pila)==ESTADO_PAUSA);
	assert(estadoSinPausa(&pila)==ESTADO_CINEMATICA);
	assert(pila.cantidad==4);
	alternarPausa(&pila);
	assert(cimaEstado(&pila)==ESTADO_CINEMATICA);
	assert(desapilarEstado(&pila)==ESTADO_CINEMATICA);
	assert(cimaEstado(&pila)==ESTADO_LABERINTO);
	assert(desapilarEstado(&pila)==ESTADO_LABERINTO);
	assert(cimaEstado(&pila)==ESTADO_MENU);
	puts("OK: pila LIFO, pausa, reanudacion y regreso al menu");
	iniciarPila(&pila,ESTADO_ARENA);
	for(int i=1;i<CAPACIDAD_PILA;i++) assert(apilarEstado(&pila,ESTADO_CINEMATICA));
	assert(!apilarEstado(&pila,ESTADO_PAUSA));
	for(int i=0;i<CAPACIDAD_PILA;i++) assert(desapilarEstado(&pila)!=ESTADO_VACIO);
	assert(desapilarEstado(&pila)==ESTADO_VACIO);
	puts("OK: limites de pila");

	TramoCine orden[]={TRAMO_DERRUMBE,TRAMO_ARQUEOLOGO,TRAMO_ALTAR,TRAMO_DESCENSO,TRAMO_AYUDA,TRAMO_TRAICION,TRAMO_TRANSFORMACION,TRAMO_PRESENTE};
	float duraciones[]={12,14,12,17,17,18,17,13};
	prepararCola(&cola,PROGRAMA_HISTORIA);
	assert(cola.cantidad==8);
	for(int i=0;i<8;i++)
	{
		assert(escenaActual(&cola)==orden[i]);
		assert(avanzarCola(&cola,duraciones[i])==(i==7));
	}
	assert(cola.cantidad==0 && cola.tiempoTotal==120);
	puts("OK: ocho escenas FIFO, historia completa de 120 segundos");
	prepararCola(&cola,PROGRAMA_HISTORIA);
	assert(!avanzarCola(&cola,27.5f));
	assert(escenaActual(&cola)==TRAMO_ALTAR && cola.tiempoTramo==1.5);
	iniciarPila(&pila,ESTADO_CINEMATICA);
	alternarPausa(&pila);
	if(!pilaEnPausa(&pila)) avanzarCola(&cola,10);
	assert(cola.tiempoTotal==27.5);
	alternarPausa(&pila);
	assert(!avanzarCola(&cola,1));
	assert(cola.tiempoTotal==28.5);
	prepararCola(&cola,PROGRAMA_HISTORIA);
	assert(cola.cantidad==8 && cola.tiempoTotal==0 && escenaActual(&cola)==TRAMO_DERRUMBE);
	for(int i=0;i<7200;i++) avanzarCola(&cola,1.0f/60);
	assert(cola.cantidad==0 && fabs(cola.tiempoTotal-120)<1e-8);
	prepararCola(&cola,PROGRAMA_VACIO);
	assert(cola.cantidad==0 && cola.tiempoTotal==0);
	puts("OK: tiempo sobrante, pausa, reinicio y salida de la historia");
	prepararCola(&cola,PROGRAMA_ALERTA);
	assert(!avanzarCola(&cola,7.5f));
	assert(avanzarCola(&cola,0.5f) && cola.tiempoTotal==8);
	prepararCola(&cola,PROGRAMA_DERROTA);
	assert(avanzarCola(&cola,4) && cola.tiempoTotal==4);
	prepararCola(&cola,PROGRAMA_VICTORIA);
	assert(avanzarCola(&cola,14) && cola.tiempoTotal==14);
	puts("OK: alerta 8 s, derrota 4 s y victoria 14 s");
	iniciarCola(&cola);
	for(int i=0;i<CAPACIDAD_COLA;i++) assert(encolarEscena(&cola,TRAMO_ALERTA,1));
	assert(!encolarEscena(&cola,TRAMO_DERROTA,1));
	for(int i=0;i<8;i++) assert(desencolarEscena(&cola));
	for(int i=0;i<8;i++) assert(encolarEscena(&cola,TRAMO_DERROTA,1));
	for(int i=0;i<8;i++) { assert(escenaActual(&cola)==TRAMO_ALERTA); assert(desencolarEscena(&cola)); }
	for(int i=0;i<8;i++) { assert(escenaActual(&cola)==TRAMO_DERROTA); assert(desencolarEscena(&cola)); }
	assert(!desencolarEscena(&cola));
	puts("OK: limites y reutilizacion circular de la cola");
	puts("Pruebas de estructuras finalizadas.");
	return 0;
}
