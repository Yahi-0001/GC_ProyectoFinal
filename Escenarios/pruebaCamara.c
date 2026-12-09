#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "camaraJugador.h"

/* simula las consultas de celdas para probar la camara sin motor ni ventana */
static int puertaAbierta;
int celdaLibre(const Laberinto *l,int f,int c,int salidaAbierta)
{
	if(f<0 || f>=l->filas || c<0 || c>=l->columnas) return 0;
	int tipo=l->mapa[f][c];
	if(tipo>=PREGUNTA && tipo<=ALTAR) return puertaAbierta;
	return tipo!=PARED && (tipo!=SALIDA || salidaAbierta);
}

static int margenLibre(const Laberinto *l,float x,float z,int abierta)
{
	for(int a=-1;a<=1;a+=2)
		for(int b=-1;b<=1;b+=2)
			if(!celdaLibre(l,(int)floorf((z+a*.17f)/TAM_CELDA),(int)floorf((x+b*.17f)/TAM_CELDA),abierta)) return 0;
	return 1;
}

static void revisar(const Laberinto *l,CamaraJugador c,int abierta)
{
	assert(isfinite(c.x) && isfinite(c.y) && isfinite(c.z));
	assert(c.distancia>=0 && c.distancia<=2.55f);
	assert(c.y>2 && c.y<2.8f);
	assert(margenLibre(l,c.x,c.z,abierta));
	/* todo el segmento de seguimiento permanece en celdas libres */
	for(int i=0;i<=100;i++)
	{
		float t=i/100.0f;
		assert(margenLibre(l,l->jugadorX+t*(c.x-l->jugadorX),l->jugadorZ+t*(c.z-l->jugadorZ),abierta));
	}
}

int main(void)
{
	Laberinto l={0};
	l.filas=5;l.columnas=7;
	for(int f=0;f<5;f++) for(int c=0;c<7;c++) l.mapa[f][c]=PARED;
	for(int c=1;c<6;c++) l.mapa[2][c]=PASILLO;
	l.mapa[2][2]=PREGUNTA;l.mapa[2][4]=SALIDA;
	l.jugadorX=9.28f;l.jugadorZ=7.5f;
	CamaraJugador cerrada=calcularCamaraJugador(&l,90,0);
	revisar(&l,cerrada,0);assert(cerrada.distancia<0.2f);assert(cerrada.y>2.5f);
	puertaAbierta=1;
	CamaraJugador abierta=calcularCamaraJugador(&l,90,0);
	revisar(&l,abierta,0);assert(abierta.distancia>2.4f);
	puts("OK: puerta cerrada recorta la camara; abierta permite seguimiento completo");
	l.jugadorX=11.72f;
	cerrada=calcularCamaraJugador(&l,270,0);revisar(&l,cerrada,0);assert(cerrada.distancia<0.2f);
	abierta=calcularCamaraJugador(&l,270,1);revisar(&l,abierta,1);assert(abierta.distancia>2.4f);
	puts("OK: salida cerrada y salida abierta");
	int total=0;
	for(int estado=0;estado<2;estado++)
	{
		puertaAbierta=estado;
		for(int f=0;f<l.filas;f++) for(int c=0;c<l.columnas;c++)
		{
			if(!celdaLibre(&l,f,c,estado)) continue;
			for(int a=0;a<3;a++) for(int b=0;b<3;b++)
			{
				l.jugadorX=c*TAM_CELDA+0.28f+a*1.22f;
				l.jugadorZ=f*TAM_CELDA+0.28f+b*1.22f;
				for(int ang=0;ang<360;ang+=5)
				{
					revisar(&l,calcularCamaraJugador(&l,(float)ang,estado),estado);total++;
				}
			}
		}
	}
	printf("OK: %d posiciones y angulos de camara, sin atravesar bloques\n",total);
	puts("Pruebas de camara finalizadas.");
	return 0;
}
