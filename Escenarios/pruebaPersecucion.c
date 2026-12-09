#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "laberinto.h"
#include "acertijos.h"

/* verifica el avance mientras el arbol del acertijo sigue abierto */
static void probarNivel(int nivel,float velocidad)
{
	Laberinto l;
	cargarNivel(&l,nivel);
	iniciarAcertijos(nivel);
	l.tiempoGracia=0;
	l.jugadorX=centroCelda(nivel==0?5:7);
	l.jugadorZ=centroCelda(1);
	assert(abrirAcertijo(PREGUNTA)==1);
	float inicial=l.villanoX;
	for(int i=0;i<40;i++) moverVillano(&l,0.05f,0);
	assert(fabsf(l.villanoX-inicial-velocidad*2)<0.01f);
	assert(!acertijoResuelto(PREGUNTA));
	float estimado=tiempoHastaCaptura(&l,0);
	for(int i=0;i<500 && estimado>=10;i++)
	{
		moverVillano(&l,0.05f,0);
		estimado=tiempoHastaCaptura(&l,0);
	}
	assert(estimado>0 && estimado<10);
	Laberinto antes=l;
	assert(tiempoHastaCaptura(&l,0)==estimado);
	assert(memcmp(&l,&antes,sizeof(l))==0);
	int pasos=0;
	while(!jugadorAlcanzado(&l) && pasos<260)
	{
		moverVillano(&l,0.05f,0);
		pasos++;
	}
	assert(jugadorAlcanzado(&l));
	assert(fabsf(pasos*0.05f-estimado)<0.06f);
	cerrarAcertijo();
	printf("OK: nivel %d, avance durante acertijo, alerta %.2f s y captura real %.2f s\n",nivel,estimado,pasos*0.05f);
}

int main(void)
{
	probarNivel(0,0.55f);
	probarNivel(1,0.85f);
	Laberinto l;
	cargarNivel(&l,0);
	iniciarAcertijos(0);
	l.tiempoGracia=0;
	l.jugadorX=centroCelda(9);
	l.jugadorZ=centroCelda(3);
	assert(isinf(tiempoHastaCaptura(&l,0)));
	puts("OK: no hay alerta a traves de una puerta cerrada sin ruta");
	puts("Pruebas de persecucion finalizadas.");
	return 0;
}
