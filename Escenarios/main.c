#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <GL/freeglut.h>
#include <GL/glu.h>
#include "laberinto.h"
#include "../Graficos/graficos.h"
#include "../Interfaz/menu.h"
#include "camaraJugador.h"
#include "../Historia/arqueologoHistoria.h"
#include "acertijos.h"
#include "cinematicas.h"
#include "../Estructuras/pilaEstados.h"
#include "../Historia/historia.h"
#include "../Arena/villanoArena.h"

#define PI 3.14159265f
#define ALTURA 3.0f
#define TIEMPO_TRAMO 60.0f
#define TIEMPO_ACERTIJO 30.0f
#define PENALIZACION 15.0f

/* variables globales */
Laberinto laberinto;
float angulo = 90, tiempoRestante = 0, tiempo = 0;
int anchoVentana = 1000, altoVentana = 720;
int ultimoTiempo = 0, mapaVisible = 0;
static PilaEstados pilaJuego;
static PantallaMenu pantallaMenu=MENU_PRINCIPAL;
static int historiaPrevia=0;
int preguntaActiva = 0;
float tiempoNivel = 0;
int rostroCargado = 0;
Cinematica cine = {0};
int puertaVisitada[4], derrotaPorTiempo;
static int alertaArmada=1, retoEnCurso=0;
static float capturaEstimada=INFINITY, relojAlerta=0;
int diamanteObtenido = 0;
static int terceraPersona=1, arqueologoCamina=0;
static float rotacionArqueologo=90.0f, tiempoPaso=0, tiempoSinAvance=1.0f;


/* permite activar el acertijo automaticamente al acercarse */
void interactuar(void);
/* la pila conserva el menu y la partida debajo de las escenas */
static EstadoJuego estadoJuego(void)
{
	return estadoSinPausa(&pilaJuego);
}
int teclas[256], especiales[256];
char mensaje[100];
float tiempoMensaje = 0;
GLuint texturaLadrillo, texturaPiso, texturaPuerta;

/* guarda un mensaje para mostrarlo durante cuatro segundos de juego */
void mostrarMensaje(const char *cadena)
{
	snprintf(mensaje,sizeof(mensaje),"%s",cadena);
	tiempoMensaje = 4.0f;
}

/* carga el nivel y reinicia el tiempo, los controles, el mapa y los acertijos */
void iniciarNivel(int nivel)
{
	historiaPrevia=0;
	pantallaMenu=MENU_NIVELES;
	cargarNivel(&laberinto,nivel);
	iniciarAcertijos(nivel);
	iniciarCinematica(&cine,SIN_CINEMATICA);
	memset(puertaVisitada,0,sizeof(puertaVisitada));
	alertaArmada=1;
	retoEnCurso=0;
	capturaEstimada=INFINITY;
	relojAlerta=0;
	derrotaPorTiempo = 0;
	diamanteObtenido = 0;
	angulo = 90;
	rotacionArqueologo=angulo;
	arqueologoCamina=0;
	tiempoPaso=0;
	tiempoSinAvance=1.0f;
	tiempo = 0;
	tiempoRestante = TIEMPO_TRAMO;
	tiempoNivel = 300;
	preguntaActiva = 0;
	iniciarPila(&pilaJuego,ESTADO_MENU);
	apilarEstado(&pilaJuego,ESTADO_LABERINTO);
	mapaVisible = 1;
	memset(teclas,0,sizeof(teclas));
	memset(especiales,0,sizeof(especiales));
	mostrarMensaje(nivel == 0 ? "Nivel 0: 30 segundos por acertijo. No te detengas!" : "Nivel 1: 4 puertas, 30 segundos por acertijo, 5 min en total.");
}

/* comprueba si se resolvieron todos los acertijos necesarios para abrir la salida */
int salidaAbierta(void)
{
	return totalResueltos() == laberinto.totalAcertijos;
}

/* genera las imagenes de ladrillos y piso mediante arreglos de pixeles y las carga en OpenGL */
void cargarTexturas(void)
{
	texturaLadrillo=cargarTexturaGC(TEX_MURO);
	texturaPiso=cargarTexturaGC(TEX_PISO);
	texturaPuerta=cargarTexturaGC(TEX_MADERA);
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
	if(texturaPuerta) glDeleteTextures(1,&texturaPuerta);
	texturaLadrillo = texturaPiso = texturaPuerta = 0;
	liberarVillanoArena();
	liberarHistoria();
}

/* establece las propiedades ambientales, difusas, especulares y el brillo del material */
void material(float r,float g,float b,float brillo)
{
	materialGC(r,g,b,.35f,brillo>=40?.62f:brillo>=20?.25f:.09f,brillo);
}

/* dibuja un cubo con normales, coordenadas de textura y dimensiones indicadas */
void cuboTextura(float ancho,float alto,float profundidad,GLuint textura)
{
	cuboTexturizadoGC(ancho,alto,profundidad,textura,1.0f/3.0f);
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
							material(0.95f,0.83f,0.68f,12);
							glPushMatrix();
								glTranslatef(0,ALTURA/2,0);
								cuboTextura(2.98f,ALTURA,2.98f,texturaPuerta);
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
							material(0.75f,0.59f,0.44f,12);
							glPushMatrix();
								glTranslatef(0,1.5f,0);
								cuboTextura(2.98f,3,2.98f,texturaPuerta);
							glPopMatrix();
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
		glRotatef(rotacion+20.0f*sinf(tiempo*2.0f),0,1,0);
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
	pantallaMenu=historiaPrevia ? MENU_PRINCIPAL : MENU_NIVELES;
	historiaPrevia=0;
	iniciarCinematica(&cine,SIN_CINEMATICA);
	cerrarAcertijo();
	preguntaActiva = 0;
	retoEnCurso=0;
	capturaEstimada=INFINITY;
	while(cimaEstado(&pilaJuego)!=ESTADO_MENU && cimaEstado(&pilaJuego)!=ESTADO_VACIO)
		desapilarEstado(&pilaJuego);
	if(cimaEstado(&pilaJuego)==ESTADO_VACIO) iniciarPila(&pilaJuego,ESTADO_MENU);
	tiempoMensaje = 0;
	memset(teclas,0,sizeof(teclas));
	memset(especiales,0,sizeof(especiales));
}

/* reinicia la cuenta regresiva al desbloquear una puerta */
void puertaResuelta(void)
{
	tiempoRestante = TIEMPO_TRAMO;
	retoEnCurso=0;
	mostrarMensaje(salidaAbierta() ? "Salida desbloqueada! Ve a la salida azul." : "Puerta abierta! Sigue avanzando.");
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
			if(estadoJuego() == ESTADO_MENU)
			{
				dibujarMenu(pantallaMenu,anchoVentana,altoVentana,tiempoMensaje>0 ? mensaje : NULL);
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
				snprintf(cadena,sizeof(cadena),"%s: %02d:%02d",salidaAbierta() ? "Tiempo para salir" : retoEnCurso ? "Tiempo del acertijo" : "Tiempo para llegar",segundos/60,segundos%60);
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
				if(laberinto.tiempoGracia > 0 && estadoJuego() == ESTADO_LABERINTO)
				{
					glColor3f(0.7f,0.9f,0.5f);
					snprintf(cadena,sizeof(cadena),"Ventaja: %d s",(int)ceilf(laberinto.tiempoGracia));
					texto(300,altoVentana-75,cadena);
				}
				glColor3f(1,1,1);
				texto(15,15,"WASD: mover | Flechas: girar | C: camara | V: atras | E: usar | M: mapa | P: pausa | R: reinicio | L: niveles");
				glColor3f(0.8f,0.8f,0.65f);
				texto(fmaxf(anchoVentana-235,15),altoVentana-25,terceraPersona ? "Camara: tercera persona (C)" : "Camara: primera persona (C)");
				if(laberinto.tiempoGracia <= 0 && estadoJuego() == ESTADO_LABERINTO && !pilaEnPausa(&pilaJuego))
				{
					glColor3f(1,0.4f,0.3f);
					texto(300,altoVentana-75,"Cuidado! El villano te sigue.");
				}
				glColor3f(1,1,1);
				if(!alertaArmada && estadoJuego()==ESTADO_LABERINTO && (capturaEstimada<10 || (retoEnCurso && tiempoRestante<=10)))
				{
					glColor3f(1,0.25f,0.2f);
					float margen=fminf(10.0f,capturaEstimada);
					if(retoEnCurso) margen=fminf(margen,tiempoRestante);
					if(laberinto.nivel==1) margen=fminf(margen,tiempoNivel);
					int segundosAlerta=(int)ceilf(fmaxf(0,margen));
					snprintf(cadena,sizeof(cadena),"Apurate! Te quedan %d segundos%s",segundosAlerta,retoEnCurso ? " para responder o escapar!" : " para ser devorado si no huyes!");
					texto(15,40,cadena);
					glColor3f(1,1,1);
				}
				else if(tiempoMensaje > 0)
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
				else if(laberinto.nivel == 0 && estadoJuego() == ESTADO_LABERINTO)
				{
					texto(15,63,salidaAbierta() ? "Busca la salida azul en el mapa." : "Sigue el pasillo hacia la puerta dorada del mapa.");
				}
				if(preguntaActiva || pilaEnPausa(&pilaJuego) || estadoJuego() != ESTADO_LABERINTO)
				{
					float x = 30, y = altoVentana/2.0f-130;
					glColor3f(0.12f,0.085f,0.055f);
					rectangulo(x,y,anchoVentana-60,260);
					glColor3f(1,0.86f,0.55f);
					if(estadoJuego() == ESTADO_DERROTA)
					{
						texto(x+20,y+190,"DERROTA - El villano te alcanzo o se termino el tiempo.");
						texto(x+20,y+150,"R: reintentar el nivel");
					}
					else if(estadoJuego() == ESTADO_ARENA)
					{
						texto(x+20,y+190,"Nivel completado! Llegaste a la zona del combate final.");
						texto(x+20,y+150,"Abriendo arena final...");
					}
					else if(pilaEnPausa(&pilaJuego))
					{
						texto(x+20,y+190,"PAUSA - P para continuar");
						texto(x+20,y+150,"R: reiniciar nivel | L: regresar al selector");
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
	iniciarGraficosGC(LUZ_LABERINTO);
	cargarTexturas();
	rostroCargado = iniciarVillanoArena();
	if(!iniciarHistoria())
	{
		fprintf(stderr,"Faltan coordenadasHumana.txt en Historia.\n");
	}
	verificarGraficosGC("Laberinto",texturaLadrillo);
	verificarGraficosGC("Piso",texturaPiso);
	verificarGraficosGC("Puertas",texturaPuerta);
}

/* inicia una cinematica y evita que se queden teclas presionadas */
void comenzarEscena(tipoCinematica tipo)
{
	if(!apilarEstado(&pilaJuego,ESTADO_CINEMATICA)) return;
	iniciarCinematica(&cine,tipo);
	memset(teclas,0,sizeof(teclas));
	memset(especiales,0,sizeof(especiales));
}

/* ejecuta las acciones del menu principal y del selector */
static void ejecutarMenu(AccionMenu accion)
{
	if(accion==ACCION_HISTORIA)
	{
		historiaPrevia=1;
		comenzarEscena(CINE_SALIDA);
		ultimoTiempo=glutGet(GLUT_ELAPSED_TIME);
	}
	else if(accion==ACCION_JUGAR) pantallaMenu=MENU_NIVELES;
	else if(accion==ACCION_CONTROLES) pantallaMenu=MENU_CONTROLES;
	else if(accion==ACCION_VOLVER) pantallaMenu=MENU_PRINCIPAL;
	else if(accion==ACCION_NIVEL0 || accion==ACCION_NIVEL1) iniciarNivel(accion==ACCION_NIVEL0 ? 0 : 1);
	else if(accion==ACCION_SALIR) { glutLeaveMainLoop(); return; }
	glutPostRedisplay();
}

/* controla la reproduccion mediante la pila y la cola existentes */
static void ejecutarControlCine(AccionMenu accion)
{
	if(accion==ACCION_REPRODUCIR) reanudarPila(&pilaJuego);
	else if(accion==ACCION_PAUSAR && !pilaEnPausa(&pilaJuego)) alternarPausa(&pilaJuego);
	else if(accion==ACCION_REINICIAR)
	{
		iniciarCinematica(&cine,cine.tipo);
		reanudarPila(&pilaJuego);
	}
	else if(accion==ACCION_SALIR_CINE) regresarNiveles();
	/* no se contabiliza el intervalo anterior a la accion */
	if(accion!=ACCION_NINGUNA) ultimoTiempo=glutGet(GLUT_ELAPSED_TIME);
	glutPostRedisplay();
}

/* muestra el ataque antes de pasar a la pantalla de derrota */
void comenzarDerrota(int porTiempo)
{
	derrotaPorTiempo = porTiempo;
	preguntaActiva = 0;
	cerrarAcertijo();
	comenzarEscena(CINE_DERROTA);
}

/* dibuja el mismo arqueologo de la historia en la posicion publicada por YAHAIRA */
static void dibujarJugador(void)
{
	glPushMatrix();
		glTranslatef(laberinto.jugadorX,0,laberinto.jugadorZ);
		glScalef(ESCALA_ARQUEOLOGO,ESCALA_ARQUEOLOGO,ESCALA_ARQUEOLOGO);
		dibujarArqueologo(0,0,0,rotacionArqueologo,arqueologoCamina ? tiempoPaso : tiempo,arqueologoCamina ? CAMINAR : REPOSO);
	glPopMatrix();
}

/* configura la camara seleccionada y dibuja la escena con doble buffer */
void display(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	if(cine.tipo != SIN_CINEMATICA)
	{
		dibujarCinematica(&cine,anchoVentana,altoVentana,texturaLadrillo,rostroCargado);
		if(pilaEnPausa(&pilaJuego)) dibujarPausaCine(anchoVentana,altoVentana);
		dibujarControlesCine(anchoVentana,altoVentana,pilaEnPausa(&pilaJuego));
		glutSwapBuffers();
		return;
	}
	if(estadoJuego() == ESTADO_MENU)
	{
		dibujarMenu(pantallaMenu,anchoVentana,altoVentana,tiempoMensaje>0 ? mensaje : NULL);
		glutSwapBuffers();
		return;
	}
	if(estadoJuego() == ESTADO_DERROTA)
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
	if(terceraPersona)
	{
		CamaraJugador camara=calcularCamaraJugador(&laberinto,angulo,salidaAbierta());
		gluLookAt(camara.x,camara.y,camara.z,camara.objetivoX,camara.objetivoY,camara.objetivoZ,0,1,0);
	}
	else
	{
		gluLookAt(laberinto.jugadorX,1.6f,laberinto.jugadorZ,
			laberinto.jugadorX+sinf(radianes),1.6f,laberinto.jugadorZ+cosf(radianes),0,1,0);
	}
	lucesGC(LUZ_LABERINTO,laberinto.jugadorX,2.3f,laberinto.jugadorZ);
	if(estadoJuego() != ESTADO_MENU)
	{
		dibujarLaberinto();
		dibujarVillano();
		if(terceraPersona) dibujarJugador();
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
		if(!pilaEnPausa(&pilaJuego) && actualizarCinematica(&cine,transcurrido))
		{
			tipoCinematica terminada = cine.tipo;
			iniciarCinematica(&cine,SIN_CINEMATICA);
			desapilarEstado(&pilaJuego);
			if(terminada == CINE_DERROTA)
			{
				apilarEstado(&pilaJuego,ESTADO_DERROTA);
			}
			else if(terminada == CINE_ALERTA)
			{
				/* no se descuentan segundos durante la escena; al volver
				   se limita el reto a diez sin recuperar tiempo perdido */
				if(retoEnCurso) tiempoRestante=fminf(tiempoRestante,10.0f);
				mostrarMensaje("Apurate! El villano esta a punto de devorarte!");
			}
			else if(terminada == CINE_SALIDA)
			{
				if(historiaPrevia)
				{
					regresarNiveles();
					pantallaMenu=MENU_NIVELES;
				}
				else abrirArena();
			}
		}
		glutPostRedisplay();
		glutTimerFunc(16,actualizar,0);
		return;
	}

	if(!pilaEnPausa(&pilaJuego) && estadoJuego() == ESTADO_LABERINTO)
	{
		tiempo += delta;
		if(preguntaActiva) arqueologoCamina=0;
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
		if(estadoJuego() == ESTADO_LABERINTO && !preguntaActiva && cine.tipo == SIN_CINEMATICA)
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
			float velocidad = magnitud > 0 ? 4.0f/magnitud : 0.0f;
			float anteriorX=laberinto.jugadorX, anteriorZ=laberinto.jugadorZ;
			moverJugador(&laberinto,(adelante*sinf(radianes)-lateral*cosf(radianes))*velocidad,(adelante*cosf(radianes)+lateral*sinf(radianes))*velocidad,delta,salidaAbierta());
			/* anima segun el desplazamiento resuelto, no solo por la tecla */
			float dx=laberinto.jugadorX-anteriorX, dz=laberinto.jugadorZ-anteriorZ;
			float avance=hypotf(dx,dz);
			if(avance>0.0001f)
			{
				tiempoSinAvance=0;
				rotacionArqueologo=atan2f(dx,dz)*180.0f/PI;
				tiempoPaso+=avance/4.0f;
			}
			else tiempoSinAvance+=delta;
			/* tolera los frames sin paso fisico del motor fijo a 60 Hz */
			arqueologoCamina=magnitud>0 && tiempoSinAvance<0.08f;
			/* abre cada pregunta automaticamente una sola vez; E permite volver */
			int fila,columna;
			int objetivo=objetivoCercano(&fila,&columna);
			if(objetivo>=PREGUNTA && objetivo<=ALTAR && !puertaVisitada[objetivo-PREGUNTA] && (objetivo!=ALTAR || cantidadReliquias()==3)) interactuar();
		}
		/* la persecucion nunca se detiene al resolver una pregunta */
		if(cine.tipo==SIN_CINEMATICA)
		{
			moverVillano(&laberinto,delta,salidaAbierta());
			if(jugadorAlcanzado(&laberinto)) comenzarDerrota(0);
			else
			{
				relojAlerta-=delta;
				if(relojAlerta<=0)
				{
					relojAlerta=0.15f;
					capturaEstimada=laberinto.tiempoGracia>0 ? INFINITY : tiempoHastaCaptura(&laberinto,salidaAbierta());
					if(capturaEstimada>=12.5f) alertaArmada=1;
					if(alertaArmada && capturaEstimada<10)
					{
						alertaArmada=0;
						comenzarEscena(CINE_ALERTA);
					}
				}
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
				if(!puertaVisitada[celda-PREGUNTA])
				{
					puertaVisitada[celda-PREGUNTA]=1;
					retoEnCurso=1;
					tiempoRestante=TIEMPO_ACERTIJO;
				}
				angulo=atan2f(centroCelda(columnaObjetivo)-laberinto.jugadorX,centroCelda(filaObjetivo)-laberinto.jugadorZ)*180/PI;
				preguntaActiva=1;
				memset(teclas,0,sizeof(teclas));
				memset(especiales,0,sizeof(especiales));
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
	(void)x; (void)y;
	if(cine.tipo != SIN_CINEMATICA)
	{
		if(tecla=='p') ejecutarControlCine(pilaEnPausa(&pilaJuego)?ACCION_REPRODUCIR:ACCION_PAUSAR);
		else if(tecla=='r') ejecutarControlCine(ACCION_REINICIAR);
		else if(tecla=='l' || tecla==27) ejecutarControlCine(ACCION_SALIR_CINE);
		return;
	}
	if(estadoJuego()==ESTADO_MENU)
	{
		ejecutarMenu(teclaMenu(pantallaMenu,tecla));
		return;
	}
	if(tecla==27 || tecla=='l')
	{
		regresarNiveles();
		return;
	}
	if(tecla == 'r')
	{
		iniciarNivel(laberinto.nivel);
		return;
	}
	if(estadoJuego() != ESTADO_LABERINTO)
	{
		return;
	}
	if(tecla == 'p')
	{
		alternarPausa(&pilaJuego);
		memset(teclas,0,sizeof(teclas));
		memset(especiales,0,sizeof(especiales));
		return;
	}
	if(pilaEnPausa(&pilaJuego))
	{
		return;
	}
	if(tecla == 'c')
	{
		terceraPersona=!terceraPersona;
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
	if(tecla == 'v')
	{
		angulo += 180.0f;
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
	if(estadoJuego()==ESTADO_MENU && pantallaMenu==MENU_NIVELES && (tecla == GLUT_KEY_F1 || tecla == GLUT_KEY_F2))
	{
		iniciarNivel(tecla == GLUT_KEY_F1 ? 0 : 1);
		return;
	}
	if(!pilaEnPausa(&pilaJuego) && tecla >= 0 && tecla < 256)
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
	if(cine.tipo != SIN_CINEMATICA)
	{
		ejecutarControlCine(clicMenu(MENU_CINEMATICA,anchoVentana,altoVentana,pilaEnPausa(&pilaJuego),x,y));
		return;
	}
	float altura = altoVentana-y;
	if(estadoJuego() != ESTADO_MENU)
	{
		if(x >= anchoVentana/2.0f-65 && x <= anchoVentana/2.0f+65 && altura >= altoVentana-38 && altura <= altoVentana-10)
		{
			regresarNiveles();
			return;
		}
		if(preguntaActiva && !pilaEnPausa(&pilaJuego) && estadoJuego() == ESTADO_LABERINTO)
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
	ejecutarMenu(clicMenu(pantallaMenu,anchoVentana,altoVentana,0,x,y));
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
	iniciarPila(&pilaJuego,ESTADO_MENU);
	pantallaMenu=MENU_PRINCIPAL;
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
