#include <assert.h>
#include <stdio.h>
#include "menu.h"
#include "../Estructuras/pilaEstados.h"
#include "../Estructuras/colaCinematicas.h"

/* verifica que las zonas visibles y los clics coincidan al redimensionar */
int main(void)
{
	int resoluciones[][2]={{1000,720},{800,600},{1280,720},{1920,1080},{640,480}};
	int pruebas=0;
	for(int r=0;r<5;r++)
	{
		int w=resoluciones[r][0],h=resoluciones[r][1];
		for(int p=MENU_PRINCIPAL;p<=MENU_CINEMATICA;p++)
			for(int pausa=0;pausa<=1;pausa++)
			{
				BotonMenu b[4];
				int n=botonesMenu(p,w,h,pausa,b);
				assert(n==(p==MENU_NIVELES?3:p==MENU_CONTROLES?1:4));
				for(int i=0;i<n;i++)
				{
					assert(b[i].x>=0 && b[i].y>=0 && b[i].x+b[i].ancho<=w && b[i].y+b[i].alto<=h);
					assert(clicMenu(p,w,h,pausa,(int)(b[i].x+b[i].ancho/2),h-(int)(b[i].y+b[i].alto/2))==(b[i].activo?b[i].accion:ACCION_NINGUNA));
					pruebas++;
				}
				assert(clicMenu(p,w,h,pausa,0,0)==ACCION_NINGUNA);
			}
	}
	printf("OK: %d botones comprobados en cinco resoluciones.\n",pruebas);
	assert(teclaMenu(MENU_PRINCIPAL,'1')==ACCION_HISTORIA);
	assert(teclaMenu(MENU_PRINCIPAL,'2')==ACCION_JUGAR);
	assert(teclaMenu(MENU_PRINCIPAL,'3')==ACCION_CONTROLES);
	assert(teclaMenu(MENU_PRINCIPAL,'4')==ACCION_SALIR);
	assert(teclaMenu(MENU_NIVELES,'1')==ACCION_NIVEL0);
	assert(teclaMenu(MENU_NIVELES,'2')==ACCION_NIVEL1);
	assert(teclaMenu(MENU_NIVELES,'L')==ACCION_VOLVER);
	assert(teclaMenu(MENU_CONTROLES,27)==ACCION_VOLVER);
	puts("OK: accesos de teclado y regreso al menu.");
	PilaEstados pila; ColaCinematicas cola;
	iniciarPila(&pila,ESTADO_MENU); apilarEstado(&pila,ESTADO_CINEMATICA);
	prepararCola(&cola,PROGRAMA_HISTORIA); avanzarCola(&cola,20);
	alternarPausa(&pila);
	assert(pilaEnPausa(&pila) && estadoSinPausa(&pila)==ESTADO_CINEMATICA);
	if(!pilaEnPausa(&pila)) avanzarCola(&cola,10);
	assert(cola.tiempoTotal==20);
	reanudarPila(&pila); avanzarCola(&cola,10); assert(cola.tiempoTotal==30);
	prepararCola(&cola,PROGRAMA_HISTORIA); assert(cola.tiempoTotal==0 && cola.cantidad==8);
	assert(avanzarCola(&cola,120) && cola.tiempoTotal==120);
	assert(desapilarEstado(&pila)==ESTADO_CINEMATICA && cimaEstado(&pila)==ESTADO_MENU);
	puts("OK: pausa, reanudacion, reinicio y duracion de 120 segundos.");
	return 0;
}
