#include <stdio.h>
#include "graficos.h"

/* valida el contexto OpenGL real sin arrancar el motor ni el videojuego */
int main(int argc,char **argv)
{
	glutInit(&argc,argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
	glutInitWindowSize(320,240);
	int ventana=glutCreateWindow("Prueba grafica Escape the Maw");
	if(!ventana) return 1;
	glutHideWindow();
	int ok=1;
	GLuint texturas[TOTAL_TEXTURAS_GC];
	iniciarGraficosGC(LUZ_LABERINTO);
	for(int i=0;i<TOTAL_TEXTURAS_GC;i++) texturas[i]=cargarTexturaGC(i);
	for(int p=LUZ_LABERINTO;p<=LUZ_RECUERDO;p++)
	{
		lucesGC(p,0,2,3);
		materialGC(.8f,.7f,.6f,.35f,.15f,12);
		for(int i=0;i<TOTAL_TEXTURAS_GC;i++)
		{
			char nombre[40]; snprintf(nombre,sizeof(nombre),"perfil %d, textura %d",p,i);
			cuboTexturizadoGC(1,1,1,texturas[i],1);
			if(!verificarGraficosGC(nombre,texturas[i])) ok=0;
		}
	}
	glDeleteTextures(TOTAL_TEXTURAS_GC,texturas);
	glutDestroyWindow(ventana);
	puts(ok?"OK: 24 combinaciones de luces, materiales y texturas.":"REVISAR: consulta las lineas anteriores.");
	return ok?0:1;
}
