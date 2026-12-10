#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "motorJuego.h"

/* prueba con el motor real, sin FreeGLUT */
static void verificar(int condicion,const char *mensaje)
{
	if(!condicion)
	{
		fprintf(stderr,"FALLO: %s\n",mensaje);
		exit(EXIT_FAILURE);
	}
	printf("OK: %s\n",mensaje);
}

static void avanzar(MotorJuego *motor,float vx,float vz,int pasos,float *x,float *z)
{
	for(int i=0;i<pasos;i++) motorMover(motor,vx,vz,1.0f/60.0f,x,z);
}

int main(void)
{
	MotorJuego motor={0};
	float x,z;
	motorAbrir(&motor,"../../assets/Configuracion/nivel0.json");
	motorMover(&motor,0,0,0,&x,&z);
	verificar(fabsf(x-10.5f)<0.01f && fabsf(z-4.5f)<0.01f,"inicio del nivel 0");
	avanzar(&motor,4,0,180,&x,&z);
	verificar(fabsf(x-17.72f)<0.08f,"puerta 0 cerrada bloquea el paso");
	motorActivar(&motor,"celda_1_6",0);
	avanzar(&motor,4,0,90,&x,&z);
	verificar(x>21.3f,"puerta 0 abierta permite avanzar");
	avanzar(&motor,4,0,240,&x,&z);
	verificar(x<=29.75f && x>=29.6f,"pared exterior del laberinto");
	motorAbrir(&motor,"../../assets/Configuracion/nivel1.json");
	avanzar(&motor,4,0,300,&x,&z);
	verificar(fabsf(x-23.72f)<0.08f,"puerta 1 cerrada bloquea el paso");
	motorActivar(&motor,"celda_1_8",0);
	avanzar(&motor,4,0,90,&x,&z);
	verificar(x>27.3f,"puerta 1 abierta permite avanzar");
	motorAbrir(&motor,"../../assets/Configuracion/arena.json");
	avanzar(&motor,5,0,240,&x,&z);
	verificar(fabsf(x-28.7f)<0.08f,"pared exterior de la arena");
	motorAbrir(&motor,"../../assets/Configuracion/arena.json");
	avanzar(&motor,-5,0,108,&x,&z);
	verificar(fabsf(x-6.0f)<0.08f,"movimiento de la arena");
	avanzar(&motor,0,-5,120,&x,&z);
	verificar(fabsf(z-23.3f)<0.08f,"columna de la arena bloquea el paso");
	motorCerrar(&motor);
	puts("Pruebas de YAHAIRA finalizadas.");
	return 0;
}
