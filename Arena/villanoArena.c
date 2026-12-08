#include <stdio.h>
#include <math.h>
#include <GL/freeglut.h>
#include "Rostro.h"
#include "Textura.h"
#include "arena.h"
#include "villanoArena.h"

#ifndef RUTA_COORDENADAS
#define RUTA_COORDENADAS "../Personajes/Villano/coordenadas.txt"
#endif

static int cargado = 0;

/* carga el archivo original sin depender de la carpeta del programa anterior */
int iniciarVillanoArena(void)
{
	FILE *archivo = fopen(RUTA_COORDENADAS,"r");
	if(archivo == NULL)
	{
		return 0;
	}

	char linea[160];
	totalNodos = 0;
	while(fgets(linea,sizeof(linea),archivo) != NULL && totalNodos < CAPACIDAD)
	{
		NODO *nodo = &mallaFacial[totalNodos];
		if(sscanf(linea,"%f %f %f %39s",&nodo->coordenada.x,&nodo->coordenada.y,&nodo->coordenada.z,nodo->nombreAnatomico) == 4)
		{
			nodo->key = totalNodos;
			nodo->aristas = NULL;
			totalNodos++;
		}
	}
	fclose(archivo);

	/* verifica los indices antes de crear las conexiones del grafo */
	if(totalNodos == 0 || totalConexiones == 0)
	{
		return 0;
	}
	for(int i = 0; i < totalConexiones; i++)
	{
		for(int j = 0; j < 3; j++)
		{
			if(conexiones[i][j] < 0 || conexiones[i][j] >= totalNodos)
			{
				return 0;
			}
		}
	}

	/* cada lado del triangulo representa una conexion entre vertices */
	int conectados[CAPACIDAD][CAPACIDAD] = {0};
	for(int i = 0; i < totalConexiones; i++)
	{
		for(int j = 0; j < 3; j++)
		{
			int origen = conexiones[i][j];
			int destino = conexiones[i][(j+1)%3];
			if(origen != destino && !conectados[origen][destino])
			{
				unirNodos(mallaFacial,origen,destino,10);
				conectados[origen][destino] = 1;
			}
		}
	}
	cargar_textura();
	cargado = 1;
	return 1;
}

/* obtiene un vertice y aplica una parte del desplazamiento de la expresion */
static PUNTO verticeRostro(int id,int reflejo,int origen,int destino,float mezcla)
{
	PUNTO punto = mallaFacial[id].coordenada;
	float ax,ay,az,bx,by,bz;
	estadoExpresion = origen;
	obtenerTraslacion(id,&ax,&ay,&az);
	estadoExpresion = destino;
	obtenerTraslacion(id,&bx,&by,&bz);
	punto.x += ax+(bx-ax)*mezcla;
	punto.y += ay+(by-ay)*mezcla;
	punto.z += az+(bz-az)*mezcla;
	punto.x *= reflejo;
	return punto;
}

/* calcula la normal unitaria de una faceta triangular */
static void normalRostro(PUNTO a,PUNTO b,PUNTO c)
{
	float x = (b.y-a.y)*(c.z-a.z)-(b.z-a.z)*(c.y-a.y);
	float y = (b.z-a.z)*(c.x-a.x)-(b.x-a.x)*(c.z-a.z);
	float z = (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
	float longitud = sqrtf(x*x+y*y+z*z);
	if(longitud > 0.00001f)
	{
		if(z < 0)
		{
			longitud = -longitud;
		}
		glNormal3f(x/longitud,y/longitud,z/longitud);
	}
	else
	{
		glNormal3f(0,0,1);
	}
}

/* dibuja la mitad original y su reflejo con las franjas de la textura original */
static void mallaRostro(int reflejo,int origen,int destino,float mezcla)
{
	glBegin(GL_TRIANGLES);
		for(int i = 0; i < totalConexiones; i++)
		{
			PUNTO a = verticeRostro(conexiones[i][0],reflejo,origen,destino,mezcla);
			PUNTO b = verticeRostro(conexiones[i][1],reflejo,origen,destino,mezcla);
			PUNTO c = verticeRostro(conexiones[i][2],reflejo,origen,destino,mezcla);
			PUNTO puntos[3] = {a,b,c};
			normalRostro(a,b,c);
			for(int j = 0; j < 3; j++)
			{
				float u = (mallaFacial[conexiones[i][j]].coordenada.x+1)/2;
				float v = 0.5f;
				if(i >= 4 && i <= 7)
				{
					u = 0.5f; v = 0.85f;
				}
				else if(i >= 14 && i <= 25)
				{
					u = 0.5f; v = 0.25f;
				}
				else if(i >= 72 && i <= 80)
				{
					u = 0.5f; v = 0.05f;
				}
				glTexCoord2f(u,v);
				glVertex3f(puntos[j].x,puntos[j].y,puntos[j].z);
			}
		}
	glEnd();
}

/* dibuja un circulo con profundidad para el iris y la pupila */
static void circulo(float x,float y,float z,float radioX,float radioY)
{
	glBegin(GL_TRIANGLE_FAN);
		glVertex3f(x,y,z);
		for(int i = 0; i <= 36; i++)
		{
			float angulo = 6.2831853f*i/36;
			glVertex3f(x+radioX*cosf(angulo),y+radioY*sinf(angulo),z);
		}
	glEnd();
}

/* recupera los colores del ojo original sin desactivar la prueba de profundidad */
static void ojoRostro(float x)
{
	glColor3f(0.02f,0.02f,0.02f);
	circulo(x,0.21f,0.065f,0.115f,0.065f);
	glColor3f(0.95f,0.80f,0.05f);
	circulo(x,0.21f,0.069f,0.048f,0.048f);
	glColor3f(0.45f,0,0.10f);
	circulo(x,0.21f,0.072f,0.024f,0.024f);
	glColor3f(1,1,1);
	circulo(x+0.009f,0.22f,0.075f,0.006f,0.006f);
}

/* dibuja solo el modelo; el main de la arena conserva las luces y la camara */
void dibujarRostroInterpolado(int origen,int destino,float mezcla)
{
	if(!cargado)
	{
		return;
	}
	int anterior = estadoExpresion;
	mezcla = fmaxf(0,fminf(1,mezcla));
	glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT | GL_TEXTURE_BIT | GL_POLYGON_BIT);
	glPushMatrix();
		glScalef(1.45f,1.0f,1.5f);
		glTranslatef(0,-0.088f,0);
		glEnable(GL_NORMALIZE);
		glEnable(GL_LIGHTING);
		glDisable(GL_CULL_FACE);
		glDisable(GL_COLOR_MATERIAL);
		materialArena(1,1,1,30);
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D,texture_id);
		glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
		glColor3f(1,1,1);
		mallaRostro(1,origen,destino,mezcla);
		mallaRostro(-1,origen,destino,mezcla);
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_LIGHTING);
		ojoRostro(0.26f);
		ojoRostro(-0.26f);
	glPopMatrix();
	glPopAttrib();
	estadoExpresion = anterior;
}

/* conserva la funcion original utilizada por la arena */
void dibujarRostroArena(int expresion,float mezcla)
{
	dibujarRostroInterpolado(1,expresion,mezcla);
}

/* libera los recursos del rostro una sola vez */
void liberarVillanoArena(void)
{
	if(cargado)
	{
		glDeleteTextures(1,&texture_id);
		texture_id = 0;
		liberarGrafo(mallaFacial,totalNodos,CAPACIDAD);
		cargado = 0;
	}
}
