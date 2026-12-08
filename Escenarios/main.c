#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <GL/freeglut.h>
#include <GL/glu.h>
#include "laberinto.h"
#include "acertijos.h"
#include "cinematicas.h"
#include "../Historia/historia.h"
#include "../Arena/villanoArena.h"

#define PI 3.14159265f
#define TAM_TEXTURA 64
#define ALTURA 3.0f
#define TIEMPO_PUERTA 60.0f
#define PENALIZACION 15.0f

/* variables globales */
Laberinto laberinto;
float angulo = 90, tiempoRestante = 0, tiempo = 0;
int anchoVentana = 1000, altoVentana = 720;
int ultimoTiempo = 0, pausa = 0, mapaVisible = 0;
int preguntaActiva = 0, estado = 0;
float tiempoNivel = 0;
int rostroCargado = 0;
Cinematica cine = {SIN_CINEMATICA,0};
int cineVisto[4], derrotaPorTiempo;
int diamanteObtenido = 0;
float anguloPuerta;

/* permite activar el acertijo automaticamente al acercarse */
void interactuar(void);
/* estado 4: seleccion de nivel */
int teclas[256], especiales[256];
char mensaje[100];
float tiempoMensaje = 0;
GLuint texturaLadrillo, texturaPiso;

/* guarda un mensaje para mostrarlo durante cuatro segundos de juego */
void mostrarMensaje(const char *cadena)
{
	snprintf(mensaje,sizeof(mensaje),"%s",cadena);
	tiempoMensaje = 4.0f;
}

/* carga el nivel y reinicia el tiempo, los controles, el mapa y los acertijos */
void iniciarNivel(int nivel)
{
	cargarNivel(&laberinto,nivel);
	iniciarAcertijos(nivel);
	iniciarCinematica(&cine,SIN_CINEMATICA);
	memset(cineVisto,0,sizeof(cineVisto));
	derrotaPorTiempo = 0;
	diamanteObtenido = 0;
	angulo = 90;
	tiempo = 0;
	tiempoRestante = TIEMPO_PUERTA;
	tiempoNivel = 300;
	preguntaActiva = 0;
	pausa = 0;
	mapaVisible = 1;
	estado = 0;
	memset(teclas,0,sizeof(teclas));
	memset(especiales,0,sizeof(especiales));
	mostrarMensaje(nivel == 0 ? "Nivel 0: 60 segundos por puerta. Acercate para iniciar." : "Nivel 1: 4 puertas, 60 segundos por tramo y 5 minutos en total.");
}

/* comprueba si se resolvieron todos los acertijos necesarios para abrir la salida */
int salidaAbierta(void)
{
	return totalResueltos() == laberinto.totalAcertijos;
}

/* genera las imagenes de ladrillos y piso mediante arreglos de pixeles y las carga en OpenGL */
void cargarTexturas(void)
{
	GLubyte imagen[TAM_TEXTURA][TAM_TEXTURA][3];
	GLuint *texturas[] = {&texturaLadrillo,&texturaPiso};

	for(int k = 0; k < 2; k++)
	{
		for(int i = 0; i < TAM_TEXTURA; i++)
		{
			for(int j = 0; j < TAM_TEXTURA; j++)
			{
				int ruido = (i*17+j*13+i*j)%19;
				int junta;

				if(k == 0)
				{
					junta = i%16 < 2 || (j+(i/16%2)*16)%32 < 2;
					imagen[i][j][0] = junta ? 59 : 127+ruido;
					imagen[i][j][1] = junta ? 49 : 75+ruido;
					imagen[i][j][2] = junta ? 40 : 47+ruido;
				}
				else
				{
					junta = i%32 < 2 || j%32 < 2;
					imagen[i][j][0] = junta ? 45 : 94+ruido;
					imagen[i][j][1] = junta ? 38 : 77+ruido;
					imagen[i][j][2] = junta ? 30 : 60+ruido;
				}
			}
		}

		glGenTextures(1,texturas[k]);
		glBindTexture(GL_TEXTURE_2D,*texturas[k]);
		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
		glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,TAM_TEXTURA,TAM_TEXTURA,0,GL_RGB,GL_UNSIGNED_BYTE,imagen);
	}

	glBindTexture(GL_TEXTURE_2D,0);
}

/* elimina las texturas de la memoria grafica al cerrar el programa */
void liberarTexturas(void)
{
	if(texturaLadrillo)
	{
		glDeleteTextures(1,&texturaLadrillo);
	}
	if(texturaPiso)
	{
		glDeleteTextures(1,&texturaPiso);
	}
	texturaLadrillo = texturaPiso = 0;
	liberarVillanoArena();
	liberarHistoria();
}

/* establece las propiedades ambientales, difusas, especulares y el brillo del material */
void material(float r,float g,float b,float brillo)
{
	GLfloat ambiente[] = {r*0.35f,g*0.35f,b*0.35f,1};
	GLfloat difusa[] = {r,g,b,1};
	float intensidad = brillo/128.0f;
	GLfloat especular[] = {intensidad,intensidad,intensidad,1};
	glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT,ambiente);
	glMaterialfv(GL_FRONT_AND_BACK,GL_DIFFUSE,difusa);
	glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,especular);
	glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,brillo);
}

/* dibuja un cubo con normales, coordenadas de textura y dimensiones indicadas */
void cuboTextura(float ancho,float alto,float profundidad,GLuint textura)
{
	GLfloat vertices[8][3] = {
		{-0.5f,-0.5f,-0.5f},{0.5f,-0.5f,-0.5f},
		{0.5f,0.5f,-0.5f},{-0.5f,0.5f,-0.5f},
		{-0.5f,-0.5f,0.5f},{0.5f,-0.5f,0.5f},
		{0.5f,0.5f,0.5f},{-0.5f,0.5f,0.5f}
	};
	int caras[6][4] = {{4,5,6,7},{1,0,3,2},{5,1,2,6},{0,4,7,3},{7,6,2,3},{0,1,5,4}};
	GLfloat normales[6][3] = {{0,0,1},{0,0,-1},{1,0,0},{-1,0,0},{0,1,0},{0,-1,0}};
	GLfloat uv[4][2] = {{0,0},{1,0},{1,1},{0,1}};

	glPushMatrix();
		glScalef(ancho,alto,profundidad);
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D,textura);

		glBegin(GL_QUADS);
		for(int i = 0; i < 6; i++)
		{
			glNormal3fv(normales[i]);
			for(int j = 0; j < 4; j++)
			{
				glTexCoord2fv(uv[j]);
				glVertex3fv(vertices[caras[i][j]]);
			}
		}
		glEnd();
		glDisable(GL_TEXTURE_2D);
	glPopMatrix();
}

/* coloca y escala un cubo sin textura utilizando la pila de matrices */
void pieza(float x,float y,float z,float ancho,float alto,float profundidad)
{
	glPushMatrix();
		glTranslatef(x,y,z);
		glScalef(ancho,alto,profundidad);
		glutSolidCube(1);
	glPopMatrix();
}

/* recorre la matriz para dibujar las paredes, el suelo, el techo, los acertijos y la salida */
void dibujarLaberinto(void)
{
	for(int i = 0; i < laberinto.filas; i++)
	{
		for(int j = 0; j < laberinto.columnas; j++)
		{
			int celda = laberinto.mapa[i][j];
			float x = centroCelda(j), z = centroCelda(i);

			glPushMatrix();
				glTranslatef(x,0,z);
				if(celda == PARED)
				{
					material(1,0.95f,0.85f,5);
					glTranslatef(0,ALTURA/2,0);
					cuboTextura(TAM_CELDA,ALTURA,TAM_CELDA,texturaLadrillo);
				}
				else
				{
					material(0.9f,0.85f,0.75f,4);
					glPushMatrix();
						glTranslatef(0,-0.05f,0);
						cuboTextura(TAM_CELDA,0.1f,TAM_CELDA,texturaPiso);
					glPopMatrix();
					glPushMatrix();
						glTranslatef(0,ALTURA+0.05f,0);
						cuboTextura(TAM_CELDA,0.1f,TAM_CELDA,texturaPiso);
					glPopMatrix();

					/* cada acertijo es una puerta que bloquea todo el pasillo */
					if(celda >= PREGUNTA && celda <= ALTAR)
					{
						if(acertijoResuelto(celda))
						{
							material(0.25f,0.8f,0.35f,12);
							pieza(0,0.035f,0,2.5f,0.07f,2.5f);
						}
						else
						{
							material(0.65f,0.44f,0.17f,12);
							glPushMatrix();
								glTranslatef(0,ALTURA/2,0);
								cuboTextura(2.98f,ALTURA,2.98f,texturaLadrillo);
							glPopMatrix();
							/* placas doradas en los cuatro lados de la puerta */
							material(1,0.72f,0.13f,50);
							for(int k = -1; k <= 1; k += 2)
							{
								pieza(k*1.51f,1.45f,0,0.06f,0.8f,0.8f);
								pieza(0,1.45f,k*1.51f,0.8f,0.8f,0.06f);
							}
						}
					}
					if(celda == RELIQUIA)
					{
						material(1,0.75f,0.1f,80);
						glPushMatrix();
							glTranslatef(0,0.75f+0.1f*sinf(tiempo*3),0);
							glRotatef(tiempo*65,0,1,0);
							glutSolidOctahedron();
						glPopMatrix();
					}
					if(celda == SALIDA)
					{
						if(salidaAbierta())
						{
							material(0.15f,0.85f,0.3f,20);
							pieza(0,0.035f,0,2.4f,0.07f,2.4f);
							if(!diamanteObtenido) dibujarDiamante(0,1.25f+0.08f*sinf(tiempo*3),0,tiempo,0.42f);
						}
						else
						{
							material(0.32f,0.13f,0.05f,12);
							pieza(0,1.5f,0,2.98f,3,2.98f);
						}
					}
				}
			glPopMatrix();
		}
	}
}

/* dibuja el rostro original orientado hacia el jugador, con una cabeza de respaldo */
void dibujarVillano(void)
{
	float distanciaX = laberinto.jugadorX-laberinto.villanoX;
	float distanciaZ = laberinto.jugadorZ-laberinto.villanoZ;
	float rotacion = atan2f(distanciaX,distanciaZ)*180/PI;

	glPushMatrix();
		glTranslatef(laberinto.villanoX,1.3f+0.12f*sinf(tiempo*5),laberinto.villanoZ);
		glRotatef(rotacion,0,1,0);
		if(rostroCargado)
		{
			glScalef(0.85f,0.85f,0.85f);
			dibujarRostroArena(3,0.55f);
			glPopMatrix();
			return;
		}
		material(0.45f,0.13f,0.10f,25);
		glutSolidSphere(0.66,20,16);
		material(1,0.32f,0.12f,40);
		for(int i = -1; i <= 1; i += 2)
		{
			glPushMatrix();
				glTranslatef(i*0.25f,0.17f,0.58f);
				glutSolidSphere(0.13,12,10);
			glPopMatrix();
		}
		material(0.06f,0.02f,0.02f,3);
		pieza(0,-0.25f,0.57f,0.52f,0.23f,0.14f);
	glPopMatrix();
}

/* dibuja una cadena de caracteres en las coordenadas indicadas de la pantalla */
void texto(float x,float y,const char *cadena)
{
	glRasterPos2f(x,y);
	for(int i = 0; cadena[i] != '\0'; i++)
	{
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,cadena[i]);
	}
}

/* dibuja un rectangulo en 2d utilizando cuatro vertices */
void rectangulo(float x,float y,float ancho,float alto)
{
	glBegin(GL_QUADS);
		glVertex2f(x,y);
		glVertex2f(x+ancho,y);
		glVertex2f(x+ancho,y+alto);
		glVertex2f(x,y+alto);
	glEnd();
}

/* dibuja el mapa completo y las posiciones del jugador, el villano y los acertijos */
void dibujarMapa(void)
{
	float tamCelda = fminf(laberinto.nivel == 0 ? 24.0f : 18.0f,fminf((anchoVentana-30.0f)/laberinto.columnas,(altoVentana-120.0f)/laberinto.filas));
	float x = anchoVentana-laberinto.columnas*tamCelda-15;
	float y = altoVentana-laberinto.filas*tamCelda-45;

	glColor3f(0.07f,0.05f,0.04f);
	rectangulo(x-4,y-4,laberinto.columnas*tamCelda+8,laberinto.filas*tamCelda+8);

	for(int i = 0; i < laberinto.filas; i++)
	{
		for(int j = 0; j < laberinto.columnas; j++)
		{
			int celda = laberinto.mapa[i][j];
			if(celda == PARED)
			{
				glColor3f(0.38f,0.24f,0.15f);
			}
			else if(celda == SALIDA)
			{
				glColor3f(0.2f,0.5f,0.9f);
			}
			else if(celda == RELIQUIA)
			{
				glColor3f(0.7f,0.4f,0.85f);
			}
			else if(celda >= PREGUNTA && celda <= ALTAR)
			{
				if(acertijoResuelto(celda))
				{
					glColor3f(0.2f,0.65f,0.3f);
				}
				else
				{
					glColor3f(0.95f,0.65f,0.12f);
				}
			}
			else
			{
				glColor3f(0.83f,0.76f,0.65f);
			}
			rectangulo(x+j*tamCelda,y+(laberinto.filas-1-i)*tamCelda,tamCelda-1,tamCelda-1);
		}
	}

	float posJugadorX = x+laberinto.jugadorX/TAM_CELDA*tamCelda;
	float posJugadorY = y+laberinto.filas*tamCelda-laberinto.jugadorZ/TAM_CELDA*tamCelda;
	float radianes = angulo*PI/180;
	glColor3f(0.1f,0.8f,0.3f);
	glBegin(GL_TRIANGLES);
		glVertex2f(posJugadorX+sinf(radianes)*tamCelda*0.45f,posJugadorY-cosf(radianes)*tamCelda*0.45f);
		glVertex2f(posJugadorX+sinf(radianes+2.5f)*tamCelda*0.4f,posJugadorY-cosf(radianes+2.5f)*tamCelda*0.4f);
		glVertex2f(posJugadorX+sinf(radianes-2.5f)*tamCelda*0.4f,posJugadorY-cosf(radianes-2.5f)*tamCelda*0.4f);
	glEnd();
	glColor3f(1,0.12f,0.1f);
	rectangulo(x+laberinto.villanoX/TAM_CELDA*tamCelda-3,y+laberinto.filas*tamCelda-laberinto.villanoZ/TAM_CELDA*tamCelda-3,6,6);
}

/* localiza una reliquia o un acertijo en la celda actual o una vecina libre */
int objetivoCercano(int *filaObjetivo,int *columnaObjetivo)
{
	int fila = (int)floorf(laberinto.jugadorZ/TAM_CELDA);
	int columna = (int)floorf(laberinto.jugadorX/TAM_CELDA);
	int direcciones[5][2] = {{0,0},{-1,0},{1,0},{0,-1},{0,1}};
	float distanciaMinima = 3.2f;
	int tipo = PASILLO;

	for(int i = 0; i < 5; i++)
	{
		int nuevaFila = fila+direcciones[i][0];
		int nuevaColumna = columna+direcciones[i][1];
		if(nuevaFila < 0 || nuevaFila >= laberinto.filas || nuevaColumna < 0 || nuevaColumna >= laberinto.columnas)
		{
			continue;
		}
		int celda = laberinto.mapa[nuevaFila][nuevaColumna];
		if(celda < PREGUNTA || celda > RELIQUIA || acertijoResuelto(celda))
		{
			continue;
		}
		float distancia = hypotf(centroCelda(nuevaColumna)-laberinto.jugadorX,centroCelda(nuevaFila)-laberinto.jugadorZ);
		if(i == 0 || distancia < distanciaMinima)
		{
			distanciaMinima = distancia;
			*filaObjetivo = nuevaFila;
			*columnaObjetivo = nuevaColumna;
			tipo = celda;
		}
	}
	return tipo;
}

/* regresa al selector sin conservar teclas ni preguntas activas */
void regresarNiveles(void)
{
	iniciarCinematica(&cine,SIN_CINEMATICA);
	cerrarAcertijo();
	preguntaActiva = 0;
	pausa = 0;
	estado = 4;
	tiempoMensaje = 0;
	memset(teclas,0,sizeof(teclas));
	memset(especiales,0,sizeof(especiales));
}

/* reinicia la cuenta regresiva al desbloquear una puerta */
void puertaResuelta(void)
{
	tiempoRestante = TIEMPO_PUERTA;
	laberinto.tiempoGracia = fmaxf(laberinto.tiempoGracia,laberinto.nivel == 0 ? 5.0f : 3.0f);
	mostrarMensaje(salidaAbierta() ? "Salida desbloqueada! Ve a la salida azul." : "Puerta abierta! Tienes 60 segundos para el siguiente tramo.");
}

/* abre la arena existente y vuelve al selector cuando termina su ventana */
void abrirArena(void)
{
	regresarNiveles();
	glutHideWindow();
#ifdef _WIN32
	int resultado = system("cd /d ..\\Arena && Arena.exe");
#else
	int resultado = system("cd ../Arena && ./Arena.exe");
#endif
	glutShowWindow();
	ultimoTiempo = glutGet(GLUT_ELAPSED_TIME);
	if(resultado != 0)
	{
		mostrarMensaje("No se pudo abrir Arena.exe. Compila con make run desde Escenarios.");
	}
}

/* dibuja los botones del selector de niveles */
void dibujarSelector(void)
{
	float ancho = fminf(560,anchoVentana-20.0f);
	float x = (anchoVentana-ancho)/2;
	float y = altoVentana/2.0f;
	glColor3f(0.08f,0.06f,0.04f);
	rectangulo(0,0,anchoVentana,altoVentana);
	glColor3f(1,0.83f,0.52f);
	texto(x,y+125,"Escape the Maw - Laberintos");
	texto(x,y+90,"Selecciona un nivel para jugar");
	glColor3f(0.31f,0.47f,0.24f);
	rectangulo(x,y,ancho,65);
	glColor3f(0.48f,0.29f,0.15f);
	rectangulo(x,y-80,ancho,65);
	glColor3f(1,1,1);
	texto(x+12,y+40,"Nivel 0 - Pruebas porque Yahaira no sabe jugar (1)");
	texto(x+12,y+14,"Extra, mega, duper facil");
	texto(x+12,y-40,"Nivel 1 - Facil (2)");
	texto(x,y-120,"WASD: mover | Flechas: girar | E: abrir puerta");
	texto(x,y-145,"ESC: salir | L: regresar al selector");
	if(tiempoMensaje > 0)
	{
		texto(15,30,mensaje);
	}
}

/* muestra el tiempo, los acertijos, los mensajes, el mapa y los estados mediante proyeccion ortografica */
void dibujarInterfaz(void)
{
	char cadena[120];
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
			if(estado == 4)
			{
				dibujarSelector();
			}
			else
			{
				glColor3f(0.08f,0.06f,0.04f);
				rectangulo(0,altoVentana-95,anchoVentana,95);
				rectangulo(0,0,anchoVentana,78);
				glColor3f(1,0.83f,0.52f);
				snprintf(cadena,sizeof(cadena),"Escape the Maw - Nivel %d",laberinto.nivel);
				texto(15,altoVentana-25,cadena);
				snprintf(cadena,sizeof(cadena),"Acertijos: %d/%d   Reliquias: %d/3",totalResueltos(),laberinto.totalAcertijos,cantidadReliquias());
				if(laberinto.nivel == 0)
				{
					snprintf(cadena,sizeof(cadena),"Acertijos: %d/%d",totalResueltos(),laberinto.totalAcertijos);
				}
				texto(15,altoVentana-50,cadena);
				int segundos = (int)ceilf(fmaxf(0,tiempoRestante));
				glColor3f(1,segundos <= 15 ? 0.3f : 0.85f,0.35f);
				snprintf(cadena,sizeof(cadena),"%s: %02d:%02d",salidaAbierta() ? "Tiempo para salir" : "Tiempo para puerta",segundos/60,segundos%60);
				texto(15,altoVentana-75,cadena);
				if(laberinto.nivel == 1)
				{
					int total = (int)ceilf(fmaxf(0,tiempoNivel));
					snprintf(cadena,sizeof(cadena),"Total: %02d:%02d",total/60,total%60);
					texto(300,altoVentana-50,cadena);
				}
				glColor3f(0.35f,0.25f,0.15f);
				rectangulo(anchoVentana/2.0f-65,altoVentana-38,130,28);
				glColor3f(1,1,1);
				texto(anchoVentana/2.0f-54,altoVentana-29,"Regresar (L)");
				if(mapaVisible)
				{
					dibujarMapa();
				}
				if(laberinto.tiempoGracia > 0 && estado == 0)
				{
					glColor3f(0.7f,0.9f,0.5f);
					snprintf(cadena,sizeof(cadena),"Ventaja: %d s",(int)ceilf(laberinto.tiempoGracia));
					texto(300,altoVentana-75,cadena);
				}
				glColor3f(1,1,1);
				texto(15,15,"WASD: mover | Flechas: girar | E: usar | M: mapa | P: pausa | R: reiniciar | L: niveles");
				if(laberinto.tiempoGracia <= 0 && estado == 0 && !preguntaActiva && !pausa)
				{
					glColor3f(1,0.4f,0.3f);
					texto(300,altoVentana-75,"Cuidado! El villano te sigue.");
				}
				glColor3f(1,1,1);
				if(tiempoMensaje > 0)
				{
					texto(15,40,mensaje);
				}
				int filaObjetivo, columnaObjetivo;
				int celda = objetivoCercano(&filaObjetivo,&columnaObjetivo);
				if(salidaAbierta() && celdaActual(&laberinto,laberinto.jugadorX,laberinto.jugadorZ)==SALIDA)
				{
					texto(15,63,"Presiona E para recoger el diamante.");
				}
				else if(celda >= PREGUNTA && celda <= RELIQUIA)
				{
					texto(15,63,"Presiona E para resolver la puerta o recoger la reliquia");
				}
				else if(laberinto.nivel == 0 && estado == 0)
				{
					texto(15,63,salidaAbierta() ? "Busca la salida azul en el mapa." : "Sigue el pasillo hacia la puerta dorada del mapa.");
				}
				if(preguntaActiva || pausa || estado != 0)
				{
					float x = 30, y = altoVentana/2.0f-130;
					glColor3f(0.12f,0.085f,0.055f);
					rectangulo(x,y,anchoVentana-60,260);
					glColor3f(1,0.86f,0.55f);
					if(estado == 1)
					{
						texto(x+20,y+190,"DERROTA - El villano te alcanzo o se termino el tiempo.");
						texto(x+20,y+150,"R: reintentar el nivel");
					}
					else if(estado == 3)
					{
						texto(x+20,y+190,"Nivel completado! Llegaste a la zona del combate final.");
						texto(x+20,y+150,"Abriendo arena final...");
					}
					else if(pausa)
					{
						texto(x+20,y+190,"PAUSA - P para continuar");
					}
					else
					{
						texto(x+20,y+225,tituloAcertijo());
						texto(x+20,y+190,preguntaAcertijo());
						for(int i = 0; i < 3; i++)
						{
							glColor3f(0.28f,0.20f,0.13f);
							rectangulo(x+15,y+145-i*30,anchoVentana-90,23);
							glColor3f(1,0.86f,0.55f);
							texto(x+20,y+150-i*30,opcionAcertijo(i));
						}
						snprintf(cadena,sizeof(cadena),"1, 2, 3: responder | E: cerrar | Error: -15 segundos");
						texto(x+20,y+30,cadena);
					}
				}
			}
		glPopMatrix();
		glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glPopAttrib();
}

/* configura el fondo, la profundidad, la iluminacion y las texturas del escenario */
void init(void)
{
	glClearColor(0.08f,0.06f,0.04f,1);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_NORMALIZE);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHT1);
	GLfloat ambiente[] = {0.42f,0.37f,0.32f,1};
	GLfloat luz0[] = {0.46f,0.41f,0.35f,1};
	GLfloat luz1[] = {1.0f,0.85f,0.6f,1};
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ambiente);
	glLightfv(GL_LIGHT0,GL_DIFFUSE,luz0);
	glLightfv(GL_LIGHT1,GL_DIFFUSE,luz1);
	glLightfv(GL_LIGHT1,GL_SPECULAR,luz1);
	glLightf(GL_LIGHT1,GL_LINEAR_ATTENUATION,0.06f);
	glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
	cargarTexturas();
	rostroCargado = iniciarVillanoArena();
	if(!iniciarHistoria()) fprintf(stderr,"Faltan coordenadasHumana.txt en Historia.\n");
}

/* inicia una cinematica y evita que se queden teclas presionadas */
void comenzarEscena(tipoCinematica tipo)
{
	iniciarCinematica(&cine,tipo);
	memset(teclas,0,sizeof(teclas));
	memset(especiales,0,sizeof(especiales));
}

/* muestra el ataque antes de pasar a la pantalla de derrota */
void comenzarDerrota(int porTiempo)
{
	derrotaPorTiempo = porTiempo;
	preguntaActiva = 0;
	cerrarAcertijo();
	comenzarEscena(CINE_DERROTA);
}

/* configura la camara en primera persona y dibuja la escena con doble buffer */
void display(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	if(cine.tipo != SIN_CINEMATICA)
	{
		dibujarCinematica(&cine,anchoVentana,altoVentana,texturaLadrillo,rostroCargado);
		glutSwapBuffers();
		return;
	}
	if(estado == 1)
	{
		dibujarGameOver(anchoVentana,altoVentana,derrotaPorTiempo);
		glutSwapBuffers();
		return;
	}
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(70,(float)anchoVentana/altoVentana,0.08,100);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	float radianes = angulo*PI/180;
	gluLookAt(laberinto.jugadorX,1.6f,laberinto.jugadorZ,
		laberinto.jugadorX+sinf(radianes),1.6f,laberinto.jugadorZ+cosf(radianes),0,1,0);
	GLfloat posicion0[] = {0.3f,1,0.4f,0};
	GLfloat posicion1[] = {laberinto.jugadorX,2.3f,laberinto.jugadorZ,1};
	glLightfv(GL_LIGHT0,GL_POSITION,posicion0);
	glLightfv(GL_LIGHT1,GL_POSITION,posicion1);
	if(estado != 4)
	{
		dibujarLaberinto();
		dibujarVillano();
	}
	dibujarInterfaz();
	glutSwapBuffers();
}

/* actualiza el tiempo, el movimiento, la persecucion y los estados mediante el temporizador */
void actualizar(int valor)
{
	(void)valor;
	int tiempoActual = glutGet(GLUT_ELAPSED_TIME);
	float transcurrido = (tiempoActual-ultimoTiempo)/1000.0f;
	float delta = fminf(transcurrido,0.05f);
	ultimoTiempo = tiempoActual;

	/* las cinematicas tienen su propio reloj y congelan la partida */
	if(cine.tipo != SIN_CINEMATICA)
	{
		if(!pausa && actualizarCinematica(&cine,transcurrido))
		{
			tipoCinematica terminada = cine.tipo;
			iniciarCinematica(&cine,SIN_CINEMATICA);
			if(terminada == CINE_ACERTIJO)
			{
				angulo = anguloPuerta;
				preguntaActiva = 1;
			}
			else if(terminada == CINE_DERROTA)
			{
				estado = 1;
			}
			else if(terminada == CINE_SALIDA)
			{
				abrirArena();
			}
		}
		glutPostRedisplay();
		glutTimerFunc(16,actualizar,0);
		return;
	}

	if(!pausa && estado == 0)
	{
		tiempo += delta;
		if(tiempoMensaje > 0)
		{
			tiempoMensaje -= delta;
		}
		tiempoRestante -= transcurrido;
		if(laberinto.nivel == 1)
		{
			tiempoNivel -= transcurrido;
		}
		if(tiempoRestante <= 0 || (laberinto.nivel == 1 && tiempoNivel <= 0))
		{
			comenzarDerrota(1);
		}
		if(estado == 0 && !preguntaActiva && cine.tipo == SIN_CINEMATICA)
		{
			/* mirar y caminar con teclado */
			if(especiales[GLUT_KEY_LEFT])
			{
				angulo += 125*delta;
			}
			if(especiales[GLUT_KEY_RIGHT])
			{
				angulo -= 125*delta;
			}
			float adelante = (teclas['w'] || especiales[GLUT_KEY_UP])-(teclas['s'] || especiales[GLUT_KEY_DOWN]);
			float lateral = teclas['d']-teclas['a'];
			float radianes = angulo*PI/180;
			float magnitud = hypotf(adelante,lateral);
			if(magnitud > 0)
			{
				float paso = 4.0f*delta/magnitud;
				moverJugador(&laberinto,(adelante*sinf(radianes)-lateral*cosf(radianes))*paso,(adelante*cosf(radianes)+lateral*sinf(radianes))*paso,salidaAbierta());
			}
			/* cerca de la puerta la cabeza espera a una distancia segura */
			int fila, columna;
			int objetivo = objetivoCercano(&fila,&columna);
			if(objetivo >= PREGUNTA && objetivo <= ALTAR && !cineVisto[objetivo-PREGUNTA] && (objetivo != ALTAR || cantidadReliquias() == 3))
			{
				interactuar();
			}
			if(cine.tipo != SIN_CINEMATICA)
			{
				glutPostRedisplay();
				glutTimerFunc(16,actualizar,0);
				return;
			}
			float distancia = hypotf(laberinto.jugadorX-laberinto.villanoX,laberinto.jugadorZ-laberinto.villanoZ);
			if(objetivo < PREGUNTA || objetivo > ALTAR || distancia > 2.2f)
			{
				moverVillano(&laberinto,delta,salidaAbierta());
			}
			if(jugadorAlcanzado(&laberinto))
			{
				comenzarDerrota(0);
			}
			
		}
	}
	glutPostRedisplay();
	glutTimerFunc(16,actualizar,0);
}

/* permite resolver el acertijo de la celda actual o recoger una reliquia con la tecla E */
void interactuar(void)
{
	/* el diamante se recoge con E en la salida abierta */
	if(salidaAbierta() && celdaActual(&laberinto,laberinto.jugadorX,laberinto.jugadorZ)==SALIDA && !diamanteObtenido)
	{
		diamanteObtenido=1;
		mostrarMensaje("Diamante obtenido! Inventario: 1 diamante.");
		comenzarEscena(CINE_SALIDA);
		return;
	}
	int filaObjetivo, columnaObjetivo;
	int celda = objetivoCercano(&filaObjetivo,&columnaObjetivo);
	if(celda == RELIQUIA)
	{
		if(agregarReliquia())
		{
			laberinto.mapa[filaObjetivo][columnaObjetivo] = PASILLO;
			mostrarMensaje("Reliquia guardada en el inventario.");
		}
	}
	else if(celda >= PREGUNTA && celda <= ALTAR)
	{
		if(acertijoResuelto(celda))
		{
			mostrarMensaje("Este acertijo ya fue resuelto.");
		}
		else
		{
			int resultado = abrirAcertijo(celda);
			if(resultado == 1)
			{
				anguloPuerta = atan2f(centroCelda(columnaObjetivo)-laberinto.jugadorX,centroCelda(filaObjetivo)-laberinto.jugadorZ)*180/PI;
				if(!cineVisto[celda-PREGUNTA])
				{
					cineVisto[celda-PREGUNTA] = 1;
					comenzarEscena(CINE_ACERTIJO);
				}
				else
				{
					angulo = anguloPuerta;
					preguntaActiva = 1;
					memset(teclas,0,sizeof(teclas));
					memset(especiales,0,sizeof(especiales));
				}
			}
			else if(resultado == -1)
			{
				mostrarMensaje("Necesitas reunir las tres reliquias.");
			}
		}
	}
	else
	{
		mostrarMensaje("Acercate a una puerta dorada o a una reliquia.");
	}
	if(salidaAbierta())
	{
		mostrarMensaje("Todos los acertijos resueltos. Ve a la salida azul del mapa.");
	}
}

/* procesa las teclas normales, las respuestas, la pausa y los cambios de nivel */
void teclado(unsigned char tecla,int x,int y)
{
	if(tecla >= 'A' && tecla <= 'Z')
	{
		tecla += 'a'-'A';
	}
	if(tecla == 27)
	{
		liberarTexturas();
		glutLeaveMainLoop();
		return;
	}
	if(tecla == 'l')
	{
		regresarNiveles();
		return;
	}
	if(cine.tipo != SIN_CINEMATICA)
	{
		if(tecla=='p') pausa=!pausa;
		if(tecla=='r') { cine.tiempo=0; pausa=0; }
		return;
	}
	if(estado == 4)
	{
		if(tecla == '1' || tecla == '2')
		{
			iniciarNivel(tecla-'1');
		}
		return;
	}
	if(tecla == 'r')
	{
		iniciarNivel(laberinto.nivel);
		return;
	}
	if(estado != 0)
	{
		return;
	}
	if(tecla == 'p')
	{
		pausa = !pausa;
		memset(teclas,0,sizeof(teclas));
		memset(especiales,0,sizeof(especiales));
		return;
	}
	if(pausa)
	{
		return;
	}
	if(tecla == 'm' && laberinto.nivel == 1)
	{
		mapaVisible = !mapaVisible;
		return;
	}
	if(preguntaActiva)
	{
		if(tecla == 'e')
		{
			cerrarAcertijo();
			preguntaActiva = 0;
		}
		else if(tecla >= '1' && tecla <= '3')
		{
			int resultado = responderAcertijo(tecla-'0');
			if(resultado == 1)
			{
				preguntaActiva = 0;
				puertaResuelta();
			}
			else if(resultado == -1)
			{
				tiempoRestante -= PENALIZACION;
				if(laberinto.nivel == 1)
				{
					tiempoNivel -= PENALIZACION;
				}
				mostrarMensaje("Incorrecto. Pierdes 15 segundos.");
				if(tiempoRestante <= 0 || (laberinto.nivel == 1 && tiempoNivel <= 0))
				{
					comenzarDerrota(1);
				}
			}
		}
		return;
	}
	if(tecla == 'e')
	{
		interactuar();
	}
	else
	{
		teclas[tecla] = 1;
	}
}

/* registra cuando el jugador deja de presionar una tecla normal */
void soltarTecla(unsigned char tecla,int x,int y)
{
	if(tecla >= 'A' && tecla <= 'Z')
	{
		tecla += 'a'-'A';
	}
	teclas[tecla] = 0;
}

/* registra cuando el jugador presiona una de las teclas especiales como las flechas */
void teclasEspeciales(int tecla,int x,int y)
{
	if(cine.tipo != SIN_CINEMATICA) return;
	if(tecla == GLUT_KEY_F1 || tecla == GLUT_KEY_F2)
	{
		iniciarNivel(tecla == GLUT_KEY_F1 ? 0 : 1);
		return;
	}
	if(tecla >= 0 && tecla < 256)
	{
		especiales[tecla] = 1;
	}
}

/* registra cuando el jugador deja de presionar una tecla especial */
void soltarEspecial(int tecla,int x,int y)
{
	if(tecla >= 0 && tecla < 256)
	{
		especiales[tecla] = 0;
	}
}

/* selecciona un nivel, vuelve al menu o responde con el raton */
void raton(int boton,int accion,int x,int y)
{
	if(boton != GLUT_LEFT_BUTTON || accion != GLUT_DOWN)
	{
		return;
	}
	if(cine.tipo != SIN_CINEMATICA) return;
	float altura = altoVentana-y;
	if(estado != 4)
	{
		if(x >= anchoVentana/2.0f-65 && x <= anchoVentana/2.0f+65 && altura >= altoVentana-38 && altura <= altoVentana-10)
		{
			regresarNiveles();
			return;
		}
		if(preguntaActiva && !pausa && estado == 0)
		{
			float base = altoVentana/2.0f-130;
			for(int i = 0; i < 3; i++)
			{
				if(x >= 50 && x <= anchoVentana-50 && altura >= base+145-i*30 && altura <= base+168-i*30)
				{
					teclado('1'+i,x,y);
					return;
				}
			}
		}
		return;
	}
	float ancho = fminf(560,anchoVentana-20.0f);
	float izquierda = (anchoVentana-ancho)/2;
	float centro = altoVentana/2.0f;
	if(x >= izquierda && x <= izquierda+ancho)
	{
		if(altura >= centro && altura <= centro+65)
		{
			iniciarNivel(0);
		}
		else if(altura >= centro-80 && altura <= centro-15)
		{
			iniciarNivel(1);
		}
	}
}

/* ajusta las dimensiones de la ventana y el area de dibujo de OpenGL */
void redimensionar(int ancho,int alto)
{
	anchoVentana = ancho > 0 ? ancho : 1;
	altoVentana = alto > 0 ? alto : 1;
	glViewport(0,0,anchoVentana,altoVentana);
}

/* crea la ventana, registra las funciones de FreeGLUT e inicia el ciclo de eventos */
int main(int argc,char **argv)
{
	glutInit(&argc,argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
	glutInitWindowSize(anchoVentana,altoVentana);
	glutCreateWindow("Escape the Maw - Laberinto");
	glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE,GLUT_ACTION_GLUTMAINLOOP_RETURNS);
	init();
	iniciarNivel(0);
	estado = 4;
	tiempoMensaje = 0;
	glutDisplayFunc(display);
	glutReshapeFunc(redimensionar);
	glutKeyboardFunc(teclado);
	glutKeyboardUpFunc(soltarTecla);
	glutMouseFunc(raton);
	glutSpecialFunc(teclasEspeciales);
	glutSpecialUpFunc(soltarEspecial);
	glutCloseFunc(liberarTexturas);
	glutIgnoreKeyRepeat(1);
	ultimoTiempo = glutGet(GLUT_ELAPSED_TIME);
	glutTimerFunc(16,actualizar,0);
	glutMainLoop();
	return 0;
}
