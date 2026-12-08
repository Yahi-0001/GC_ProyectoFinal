#include <stdio.h>
#include <math.h>
#include <string.h>
#include <GL/freeglut.h>
#include <GL/glu.h>
#include "arena.h"
#include "combate.h"
#include "villanoArena.h"
#include "../Historia/historia.h"

/* variables globales */
Combate combate = {0};
int anchoVentana = 1000, altoVentana = 720;
int ultimoTiempo = 0, pausa = 0;
int teclas[256], especiales[256];
int rostroCargado = 0;
float tiempoVictoria = 0;

/* reinicia el combate y limpia las teclas presionadas */
void reiniciar(void)
{
	iniciarCombate(&combate);
	tiempoVictoria = 0;
	memset(teclas,0,sizeof(teclas));
	memset(especiales,0,sizeof(especiales));
	pausa = 0;
}

/* libera los recursos al cerrar la ventana */
void liberarRecursos(void)
{
	liberarProyectiles(&combate);
	liberarTexturasArena();
	liberarVillanoArena();
	liberarHistoria();
}

/* inicializa OpenGL, las luces y las texturas */
void init(void)
{
	glClearColor(0.13f,0.10f,0.08f,1);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_NORMALIZE);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHT1);

	GLfloat ambiente[] = {0.30f,0.27f,0.23f,1};
	GLfloat difusa0[] = {0.78f,0.67f,0.56f,1};
	GLfloat especular0[] = {0.35f,0.32f,0.29f,1};
	GLfloat difusa1[] = {0.85f,0.70f,0.48f,1};
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ambiente);
	glLightfv(GL_LIGHT0,GL_DIFFUSE,difusa0);
	glLightfv(GL_LIGHT0,GL_SPECULAR,especular0);
	glLightfv(GL_LIGHT1,GL_DIFFUSE,difusa1);
	glLightfv(GL_LIGHT1,GL_SPECULAR,difusa1);
	glLightf(GL_LIGHT1,GL_CONSTANT_ATTENUATION,1);
	glLightf(GL_LIGHT1,GL_LINEAR_ATTENUATION,0.06f);
	glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
	cargarTexturasArena();
}

/* coloca una esfera en una posicion con las dimensiones indicadas */
static void esfera(float x,float y,float z,float ancho,float alto,float profundidad)
{
	glPushMatrix();
		glTranslatef(x,y,z);
		glScalef(ancho,alto,profundidad);
		glutSolidSphere(1,20,16);
	glPopMatrix();
}

/* dibuja el rostro original mirando hacia la posicion del jugador */
void dibujarVillano(void)
{
	float x = combate.jugadorX-combate.villanoX;
	float z = combate.jugadorZ-combate.villanoZ;
	float angulo = atan2f(x,z)*180/PI;
	/* el rostro se enoja al lanzar una esfera y vuelve a su expresion normal */
	float mezcla = fmaxf(0,1-(INTERVALO_ESFERA-combate.tiempoAtaque)/0.7f);
	if(combate.tiempo < INTERVALO_ESFERA)
	{
		mezcla = 0;
	}
	int expresion = combate.estado == DERROTA ? 2 : (combate.vidaVillano <= 20 ? 4 : 3);
	if(expresion != 3)
	{
		mezcla = 1;
	}

	glPushMatrix();
		glTranslatef(combate.villanoX,combate.villanoY,combate.villanoZ);
		glRotatef(angulo,0,1,0);
		dibujarRostroArena(expresion,mezcla);
	glPopMatrix();
}

/* recorre la lista enlazada y dibuja los proyectiles que siguen activos */
void dibujarProyectiles(void)
{
	Proyectil *aux = combate.proyectiles;
	glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
		glDisable(GL_LIGHTING);
		glDisable(GL_TEXTURE_2D);
		while(aux != NULL)
		{
			float radio = aux->enemigo ? RADIO_ESFERA : 0.08f;
			if(aux->enemigo)
			{
				glColor3f(1,0.22f,0.05f);
			}
			else
			{
				glColor3f(1,0.8f,0.2f);
			}
			esfera(aux->x,aux->y,aux->z,radio,radio,radio);
			aux = aux->siguiente;
		}
	glPopAttrib();
}

/* escribe texto en la posicion indicada de la pantalla */
void texto(float x,float y,const char *cadena)
{
	glRasterPos2f(x,y);
	for(int i = 0; cadena[i] != '\0'; i++)
	{
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,cadena[i]);
	}
}

/* dibuja un rectangulo para las barras de vida y la interfaz */
static void rectangulo(float x,float y,float ancho,float alto)
{
	glBegin(GL_QUADS);
		glVertex2f(x,y);
		glVertex2f(x+ancho,y);
		glVertex2f(x+ancho,y+alto);
		glVertex2f(x,y+alto);
	glEnd();
}

/* dibuja una barra cuyo ancho depende de los puntos de vida */
static void barraVida(float x,float y,float ancho,int vida,float r,float g,float b)
{
	glColor3f(0.18f,0.15f,0.13f);
	rectangulo(x,y,ancho,15);
	glColor3f(r,g,b);
	rectangulo(x,y,ancho*vida/VIDA_MAXIMA,15);
}

/* dibuja la interfaz con proyeccion ortografica, vida, mira y estados */
void dibujarInterfaz(void)
{
	char cadena[80];
	glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
	glDisable(GL_LIGHTING);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_TEXTURE_2D);
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
		glLoadIdentity();
		gluOrtho2D(0,anchoVentana,0,altoVentana);
		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
			glLoadIdentity();
			float ancho = anchoVentana*0.32f;
			float derecha = anchoVentana-ancho-20;
			glColor3f(1,1,1);
			snprintf(cadena,sizeof(cadena),"Arqueologo: %d / 100",combate.vidaJugador);
			texto(20,altoVentana-25,cadena);
			snprintf(cadena,sizeof(cadena),"Villano: %d / 100",combate.vidaVillano);
			texto(derecha,altoVentana-25,cadena);
			barraVida(20,altoVentana-50,ancho,combate.vidaJugador,0.25f,0.75f,0.35f);
			barraVida(derecha,altoVentana-50,ancho,combate.vidaVillano,0.85f,0.23f,0.18f);
			glColor3f(1,1,1);
			texto(20,40,"WASD / flechas - Movimiento | Espacio / clic - Disparar");
			texto(20,15,"P - Pausa | R - Reiniciar | L / ESC - Regresar | Municion ilimitada");
			glColor3f(0.35f,0.25f,0.15f);
			rectangulo(anchoVentana/2.0f-65,altoVentana-83,130,28);
			glColor3f(1,1,1);
			texto(anchoVentana/2.0f-54,altoVentana-74,"Regresar (L)");

			/* mira de la camara */
			float x = anchoVentana/2.0f, y = altoVentana/2.0f;
			if(combate.estado == COMBATIENDO && !pausa)
			{
				glBegin(GL_LINES);
					glVertex2f(x-9,y); glVertex2f(x+9,y);
					glVertex2f(x,y-9); glVertex2f(x,y+9);
				glEnd();
			}
			else
			{
				glColor3f(0.12f,0.10f,0.08f);
				rectangulo(x-140,y-45,280,90);
				glColor3f(1,0.85f,0.60f);
				if(combate.estado == VICTORIA)
				{
					texto(x-40,y+10,"VICTORIA");
				}
				else if(combate.estado == DERROTA)
				{
					texto(x-50,y+10,"GAME OVER");
				}
				else
				{
					texto(x-30,y+10,"PAUSA");
				}
				texto(x-105,y-20,pausa ? "P - Reanudar combate" : "R - Reiniciar combate");
			}
		glPopMatrix();
		glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glPopAttrib();
}

/* configura la camara en primera persona y renderiza la escena */
void display(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	if(combate.estado == VICTORIA)
	{
		dibujarVictoria(tiempoVictoria,anchoVentana,altoVentana);
		glutSwapBuffers();
		return;
	}
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(65,(double)anchoVentana/altoVentana,0.1,100);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	float radianes = combate.angulo*PI/180.0f;
	gluLookAt(combate.jugadorX,ALTURA_OJOS,combate.jugadorZ,
		combate.jugadorX+sinf(radianes),ALTURA_OJOS,combate.jugadorZ-cosf(radianes),0,1,0);

	/* luz global y luz puntual sobre el jugador */
	GLfloat posicion0[] = {1,5,2,0};
	GLfloat posicion1[] = {combate.jugadorX,2.6f,combate.jugadorZ,1};
	glLightfv(GL_LIGHT0,GL_POSITION,posicion0);
	glLightfv(GL_LIGHT1,GL_POSITION,posicion1);

	dibujarArena();
	if(combate.estado != VICTORIA)
	{
		dibujarVillano();
	}
	dibujarProyectiles();
	dibujarInterfaz();
	glutSwapBuffers();
}

/* actualiza el movimiento y el combate aproximadamente cada 16 milisegundos */
void actualizar(int valor)
{
	(void)valor;
	int tiempoActual = glutGet(GLUT_ELAPSED_TIME);
	float delta = (tiempoActual-ultimoTiempo)/1000.0f;
	ultimoTiempo = tiempoActual;
	if(combate.estado == VICTORIA && !pausa) tiempoVictoria=fminf(DURACION_VICTORIA,tiempoVictoria+fmaxf(0,delta));
	delta = fminf(delta,0.05f);

	if(!pausa && combate.estado == COMBATIENDO)
	{
		if(especiales[GLUT_KEY_LEFT])
		{
			combate.angulo -= 105*delta;
		}
		if(especiales[GLUT_KEY_RIGHT])
		{
			combate.angulo += 105*delta;
		}
		float avance = (teclas['w'] || especiales[GLUT_KEY_UP])-(teclas['s'] || especiales[GLUT_KEY_DOWN]);
		float lateral = teclas['d']-teclas['a'];
		moverJugadorArena(&combate,avance,lateral,delta);
		if(teclas[' '])
		{
			disparar(&combate);
		}
		actualizarCombate(&combate,delta);
	}
	glutPostRedisplay();
	glutTimerFunc(16,actualizar,0);
}

/* controla la pausa, el reinicio, la salida y las teclas de movimiento */
void teclado(unsigned char tecla,int x,int y)
{
	(void)x;
	(void)y;
	if(tecla >= 'A' && tecla <= 'Z')
	{
		tecla += 'a'-'A';
	}
	if(tecla == 27 || tecla == 'l')
	{
		glutLeaveMainLoop();
		return;
	}
	if(tecla == 'r' && combate.estado == VICTORIA)
	{
		tiempoVictoria=0;
		pausa=0;
		return;
	}
	if(tecla == 'n' && combate.estado == VICTORIA)
	{
		reiniciar();
		return;
	}
	if(tecla == 'r')
	{
		reiniciar();
		return;
	}
	if(tecla == 'p' && combate.estado != DERROTA)
	{
		pausa = !pausa;
		memset(teclas,0,sizeof(teclas));
		memset(especiales,0,sizeof(especiales));
		return;
	}
	if(!pausa && combate.estado == COMBATIENDO)
	{
		teclas[tecla] = 1;
	}
}

/* registra cuando se deja de presionar una tecla */
void soltarTecla(unsigned char tecla,int x,int y)
{
	(void)x;
	(void)y;
	if(tecla >= 'A' && tecla <= 'Z')
	{
		tecla += 'a'-'A';
	}
	teclas[tecla] = 0;
}

/* registra las flechas de direccion */
void teclasEspeciales(int tecla,int x,int y)
{
	(void)x;
	(void)y;
	if(!pausa && combate.estado == COMBATIENDO && tecla >= 0 && tecla < 256)
	{
		especiales[tecla] = 1;
	}
}

/* registra cuando se deja de presionar una flecha */
void soltarEspecial(int tecla,int x,int y)
{
	(void)x;
	(void)y;
	if(tecla >= 0 && tecla < 256)
	{
		especiales[tecla] = 0;
	}
}

/* dispara hacia el centro de la pantalla con el boton izquierdo del raton */
void raton(int boton,int estado,int x,int y)
{
	float altura = altoVentana-y;
	if(combate.estado == VICTORIA)
	{
		if(tiempoVictoria>=10 && boton==GLUT_LEFT_BUTTON && estado==GLUT_DOWN && fabsf(x-anchoVentana/2.0f)<=65 && altura>=altoVentana/2.0f-65 && altura<=altoVentana/2.0f-35) glutLeaveMainLoop();
		return;
	}
	if(boton == GLUT_LEFT_BUTTON && estado == GLUT_DOWN && x >= anchoVentana/2.0f-65 && x <= anchoVentana/2.0f+65 && altura >= altoVentana-83 && altura <= altoVentana-55)
	{
		glutLeaveMainLoop();
		return;
	}
	if(boton == GLUT_LEFT_BUTTON && estado == GLUT_DOWN && !pausa)
	{
		disparar(&combate);
	}
}

/* ajusta las dimensiones de la ventana */
void redimensionar(int ancho,int alto)
{
	anchoVentana = ancho > 0 ? ancho : 1;
	altoVentana = alto > 0 ? alto : 1;
	glViewport(0,0,anchoVentana,altoVentana);
}

/* crea la ventana y registra las funciones del ciclo de eventos */
int main(int argc,char **argv)
{
	glutInit(&argc,argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
	glutInitWindowSize(anchoVentana,altoVentana);
	glutCreateWindow("Escape the Maw - Arena final");
	glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE,GLUT_ACTION_GLUTMAINLOOP_RETURNS);
	init();
	rostroCargado = iniciarVillanoArena();
	if(!iniciarHistoria()) fprintf(stderr,"Faltan coordenadasHumana.txt en Historia.\n");
	if(!rostroCargado)
	{
		fprintf(stderr,"No se pudo cargar el rostro original. Revisa coordenadas.txt.\n");
		liberarRecursos();
		return 1;
	}
	reiniciar();
	glutDisplayFunc(display);
	glutReshapeFunc(redimensionar);
	glutKeyboardFunc(teclado);
	glutKeyboardUpFunc(soltarTecla);
	glutSpecialFunc(teclasEspeciales);
	glutSpecialUpFunc(soltarEspecial);
	glutMouseFunc(raton);
	glutCloseFunc(liberarRecursos);
	glutIgnoreKeyRepeat(1);
	ultimoTiempo = glutGet(GLUT_ELAPSED_TIME);
	glutTimerFunc(16,actualizar,0);
	glutMainLoop();
	liberarProyectiles(&combate);
	return 0;
}
