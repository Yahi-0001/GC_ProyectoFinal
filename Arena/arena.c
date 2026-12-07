#include <GL/freeglut.h>
#include "arena.h"

#define TAM_TEXTURA 64

static GLuint texturaLadrillo,texturaPiso;

/* genera las texturas de ladrillos y piedra utilizando arreglos de pixeles */
void cargarTexturasArena(void)
{
	GLubyte imagen[TAM_TEXTURA][TAM_TEXTURA][3];
	GLuint texturas[2];
	glGenTextures(2,texturas);
	texturaLadrillo = texturas[0];
	texturaPiso = texturas[1];

	for(int k = 0; k < 2; k++)
	{
		for(int i = 0; i < TAM_TEXTURA; i++)
		{
			for(int j = 0; j < TAM_TEXTURA; j++)
			{
				int ruido = (i*17+j*13+i*j*3)%22;
				int junta = k == 0 ? (i%16 < 2 || (j+(i/16%2)*16)%32 < 2) : (i%32 < 2 || j%32 < 2);
				imagen[i][j][0] = junta ? 65 : (k == 0 ? 145 : 148)+ruido;
				imagen[i][j][1] = junta ? 53 : (k == 0 ? 99 : 129)+ruido;
				imagen[i][j][2] = junta ? 44 : (k == 0 ? 70 : 106)+ruido;
			}
		}
		glBindTexture(GL_TEXTURE_2D,texturas[k]);
		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
		glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,TAM_TEXTURA,TAM_TEXTURA,0,GL_RGB,GL_UNSIGNED_BYTE,imagen);
	}
	glBindTexture(GL_TEXTURE_2D,0);
}

/* libera las texturas al cerrar la ventana */
void liberarTexturasArena(void)
{
	glDeleteTextures(1,&texturaLadrillo);
	glDeleteTextures(1,&texturaPiso);
	texturaLadrillo = texturaPiso = 0;
}

/* asigna las propiedades ambientales, difusas, especulares y de brillo */
void materialArena(float r,float g,float b,float brillo)
{
	GLfloat ambiente[] = {r*0.35f,g*0.35f,b*0.35f,1};
	GLfloat difusa[] = {r,g,b,1};
	GLfloat especular[] = {brillo/128,brillo/128,brillo/128,1};
	glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT,ambiente);
	glMaterialfv(GL_FRONT_AND_BACK,GL_DIFFUSE,difusa);
	glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,especular);
	glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,brillo);
}

/* dibuja un cubo con normales y coordenadas de textura en sus seis caras */
static void cuboTextura(float ancho,float alto,float profundidad,GLuint textura)
{
	const GLfloat vertices[8][3] = {
		{-0.5f,-0.5f,-0.5f},{0.5f,-0.5f,-0.5f},{0.5f,0.5f,-0.5f},{-0.5f,0.5f,-0.5f},
		{-0.5f,-0.5f,0.5f},{0.5f,-0.5f,0.5f},{0.5f,0.5f,0.5f},{-0.5f,0.5f,0.5f}
	};
	const int caras[6][4] = {{4,5,6,7},{1,0,3,2},{5,1,2,6},{0,4,7,3},{7,6,2,3},{0,1,5,4}};
	const GLfloat normales[6][3] = {{0,0,1},{0,0,-1},{1,0,0},{-1,0,0},{0,1,0},{0,-1,0}};
	const GLfloat uv[4][2] = {{0,0},{1,0},{1,1},{0,1}};
	float u[] = {ancho,ancho,profundidad,profundidad,ancho,ancho};
	float v[] = {alto,alto,alto,alto,profundidad,profundidad};

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D,textura);
	glPushMatrix();
		glScalef(ancho,alto,profundidad);
		glBegin(GL_QUADS);
			for(int i = 0; i < 6; i++)
			{
				glNormal3fv(normales[i]);
				for(int j = 0; j < 4; j++)
				{
					glTexCoord2f(uv[j][0]*u[i]/2,uv[j][1]*v[i]/2);
					glVertex3fv(vertices[caras[i][j]]);
				}
			}
		glEnd();
	glPopMatrix();
	glDisable(GL_TEXTURE_2D);
}

/* coloca un cubo texturizado en una posicion del escenario */
static void pieza(float x,float y,float z,float ancho,float alto,float profundidad,GLuint textura)
{
	glPushMatrix();
		glTranslatef(x,y,z);
		cuboTextura(ancho,alto,profundidad,textura);
	glPopMatrix();
}

/* dibuja la base, el cuerpo y el capitel de una columna */
static void columna(float x,float z)
{
	glPushMatrix();
		glTranslatef(x,0,z);
		pieza(0,0.2f,0,2,0.4f,2,texturaPiso);
		pieza(0,2.5f,0,1.5f,4.2f,1.5f,texturaLadrillo);
		pieza(0,4.8f,0,2,0.4f,2,texturaPiso);
	glPopMatrix();
}

/* dibuja una antorcha decorativa con una llama que no es fuente de luz */
static void antorcha(float x,float z)
{
	glPushMatrix();
		glTranslatef(x,2.8f,z);
		materialArena(0.35f,0.18f,0.08f,8);
		glPushMatrix();
			glScalef(0.14f,0.65f,0.14f);
			glutSolidCube(1);
		glPopMatrix();
		glTranslatef(0,0.45f,0);
		glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
			glDisable(GL_LIGHTING);
			glColor3f(1,0.53f,0.12f);
			glScalef(0.16f,0.35f,0.16f);
			glutSolidSphere(1,12,8);
		glPopAttrib();
	glPopMatrix();
}

/* dibuja el suelo, paredes, columnas y elementos decorativos de la arena */
void dibujarArena(void)
{
	materialArena(0.85f,0.8f,0.72f,8);
	pieza(15,-0.15f,15,30,0.3f,30,texturaPiso);
	materialArena(0.87f,0.75f,0.65f,6);
	pieza(15,2.5f,0.5f,30,ALTURA_ARENA,1,texturaLadrillo);
	pieza(15,2.5f,29.5f,30,ALTURA_ARENA,1,texturaLadrillo);
	pieza(0.5f,2.5f,15,1,ALTURA_ARENA,28,texturaLadrillo);
	pieza(29.5f,2.5f,15,1,ALTURA_ARENA,28,texturaLadrillo);
	for(int i = 0; i < TOTAL_COLUMNAS; i++)
	{
		columna(columnas[i][0],columnas[i][1]);
	}

	/* plataforma a ras del piso y puerta decorativa de entrada */
	materialArena(0.95f,0.77f,0.43f,14);
	pieza(15,0.005f,5,7,0.01f,5,texturaPiso);
	materialArena(0.34f,0.20f,0.12f,12);
	pieza(15,1.75f,29.04f,4,3.5f,0.08f,texturaLadrillo);

	antorcha(1.15f,8);
	antorcha(28.85f,8);
	antorcha(1.15f,22);
	antorcha(28.85f,22);
}
