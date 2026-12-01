

#include <stdio.h>
#include <stdlib.h>
#include <GL/freeglut.h>
#include <GL/glu.h>
#include "arqueologo.h"

//variables globales
float rotacionX = 0;
float rotacionY = 25;
float tiempo = 0;

int ultimoTiempo = 0;
int pausa = 0;
int ortografica = 0;

int anchoVentana = 800;
int altoVentana = 700;

animacionArqueologo animacion = REPOSO;

//inicializacion
void init(void)
{
    glClearColor(0.12f, 0.10f, 0.08f, 1.0f);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);

    //luz ambiental
    GLfloat ambiente[] = {0.25f, 0.25f, 0.22f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambiente);

    //luz direccional
    GLfloat difusa0[] = {0.8f, 0.75f, 0.65f, 1.0f};
    GLfloat especular0[] = {0.5f, 0.5f, 0.5f, 1.0f};

    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa0);
    glLightfv(GL_LIGHT0, GL_SPECULAR, especular0);

    //luz puntual
    GLfloat difusa1[] = {0.5f, 0.4f, 0.3f, 1.0f};
    GLfloat especular1[] = {0.5f, 0.4f, 0.3f, 1.0f};

    glLightfv(GL_LIGHT1, GL_DIFFUSE, difusa1);
    glLightfv(GL_LIGHT1, GL_SPECULAR, especular1);

    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.05f);

    //textura del arqueologo
    cargarTexturaA();
}

//proyeccion
void configurarProyeccion(void)
{
    float aspecto = (float)anchoVentana / altoVentana;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if(ortografica == 1)
    {
        glOrtho(-1.5f * aspecto, 1.5f * aspecto,
                -1.5f, 1.5f, 0.1f, 100.0f);
    }
    else
    {
        gluPerspective(45.0, aspecto, 0.1, 100.0);
    }

    glMatrixMode(GL_MODELVIEW);
}

//suelo
void dibujarSuelo(void)
{
    GLfloat ambiente[] = {0.15f, 0.10f, 0.06f, 1.0f};
    GLfloat difusa[] = {0.35f, 0.25f, 0.15f, 1.0f};
    GLfloat especular[] = {0.05f, 0.05f, 0.05f, 1.0f};

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambiente);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, difusa);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, especular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 5.0f);

    glDisable(GL_TEXTURE_2D);

    glBegin(GL_QUADS);
        glNormal3f(0, 1, 0);

        glVertex3f(-3, -0.01f, 3);
        glVertex3f(3, -0.01f, 3);
        glVertex3f(3, -0.01f, -3);
        glVertex3f(-3, -0.01f, -3);
    glEnd();
}

//texto
void texto(float x, float y, const char *cadena)
{
    glRasterPos2f(x,y);

    for(int i = 0; cadena[i] != '\0'; i++)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, cadena[i]);
    }
}

//interfaz
void dibujarInterfaz(void)
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_TEXTURE_2D);

    glMatrixMode(GL_PROJECTION);

    glPushMatrix();
        glLoadIdentity();
        gluOrtho2D(0, anchoVentana, 0, altoVentana);

        glMatrixMode(GL_MODELVIEW);

        glPushMatrix();
            glLoadIdentity();

            //titulo
            glColor3f(1.0f, 0.85f, 0.60f);
            texto(20, altoVentana - 30, "Escape the Maw - Arqueologo");

            //animacion actual
            glColor3f(1, 1, 1);

            switch(animacion)
            {
                case REPOSO:
                    texto(20, altoVentana - 60, "Estado: Reposo");
                    break;

                case CAMINAR:
                    texto(20, altoVentana - 60, "Estado: Caminar");
                    break;

                case CORRER:
                    texto(20, altoVentana - 60, "Estado: Correr");
                    break;

                case SALTAR:
                    texto(20, altoVentana - 60, "Estado: Saltar");
                    break;

                case DISPARAR:
                    texto(20, altoVentana - 60, "Estado: Disparar");
                    break;
            }

            //controles
            texto(20, 120, "1 - Reposo");
            texto(20, 100, "2 - Caminar");
            texto(20, 80, "3 - Correr");
            texto(20, 60, "4 - Saltar");
            texto(20, 40, "5 - Disparar");
            texto(20, 20, "Flechas - Rotar");

            texto(anchoVentana - 220, 80, "P - Pausar");
            texto(anchoVentana - 220, 60, "O - Proyeccion");
            texto(anchoVentana - 220, 40, "R - Reiniciar");
            texto(anchoVentana - 220, 20, "ESC - Salir");

            //pausa
            if(pausa == 1)
            {
                glColor3f(1, 0.8f, 0);
                texto(anchoVentana / 2 - 35, altoVentana - 60, "PAUSA");
            }

        glPopMatrix();

        glMatrixMode(GL_PROJECTION);

    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);

    glPopAttrib();
}

//mostrar escena
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    configurarProyeccion();

    glLoadIdentity();

    //camara
    gluLookAt(0, 1.6f, 4.5f,
              0, 1.1f, 0,
              0, 1, 0);

    //posicion de las luces
    GLfloat posicion0[] = {2, 5, 3, 0};
    GLfloat posicion1[] = {-2, 3, 2, 1};

    glLightfv(GL_LIGHT0, GL_POSITION, posicion0);
    glLightfv(GL_LIGHT1, GL_POSITION, posicion1);

    //suelo
    dibujarSuelo();

    //arqueologo
    glPushMatrix();
        glTranslatef(0, 1.1f, 0);
        glRotatef(rotacionX, 1, 0, 0);
        glTranslatef(0, -1.1f, 0);

        dibujarArqueologo(0, 0, 0, rotacionY, tiempo, animacion);

    glPopMatrix();

    //interfaz
    dibujarInterfaz();

    glutSwapBuffers();
}

//temporizador y animaciones
void actualizar(int valor)
{
    int tiempoActual = glutGet(GLUT_ELAPSED_TIME);

    float delta = (tiempoActual - ultimoTiempo) / 1000.0f;

    ultimoTiempo = tiempoActual;

    if(pausa == 0)
    {
        tiempo += delta;

        //terminar salto
        if(animacion == SALTAR && tiempo >= 0.9f)
        {
            animacion = REPOSO;
            tiempo = 0;
        }

        //terminar disparo
        if(animacion == DISPARAR && tiempo >= 0.4f)
        {
            animacion = REPOSO;
            tiempo = 0;
        }
    }

    glutPostRedisplay();

    glutTimerFunc(16, actualizar, 0);
}

//teclado
void teclado(unsigned char tecla, int x, int y)
{
    switch(tecla)
    {
        case '1':
            animacion = REPOSO;
            tiempo = 0;
            break;

        case '2':
            animacion = CAMINAR;
            tiempo = 0;
            break;

        case '3':
            animacion = CORRER;
            tiempo = 0;
            break;

        case '4':
        case ' ':
            animacion = SALTAR;
            tiempo = 0;
            break;

        case '5':
            animacion = DISPARAR;
            tiempo = 0;
            break;

        case 'p':
        case 'P':
            pausa = !pausa;
            break;

        case 'o':
        case 'O':
            ortografica = !ortografica;
            break;

        case 'r':
        case 'R':
            rotacionX = 0;
            rotacionY = 25;
            tiempo = 0;
            pausa = 0;
            animacion = REPOSO;
            break;

        case 'q':
        case 'Q':
        case 27:
            liberarTexturaA();
            glutLeaveMainLoop();
            break;
    }

    glutPostRedisplay();
}

//teclas especiales
void teclasEspeciales(int tecla, int x, int y)
{
    switch(tecla)
    {
        case GLUT_KEY_LEFT:
            rotacionY -= 5;
            break;

        case GLUT_KEY_RIGHT:
            rotacionY += 5;
            break;

        case GLUT_KEY_UP:
            rotacionX -= 5;
            break;

        case GLUT_KEY_DOWN:
            rotacionX += 5;
            break;
    }

    glutPostRedisplay();
}

//redimensionar ventana
void redimensionar(int ancho, int alto)
{
    if(alto == 0)
    {
        alto = 1;
    }

    anchoVentana = ancho;
    altoVentana = alto;

    glViewport(0, 0, ancho, alto);

    configurarProyeccion();
}

//funcion principal
int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    glutInitWindowSize(anchoVentana, altoVentana);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Escape the Maw - Arqueologo");

    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(redimensionar);
    glutKeyboardFunc(teclado);
    glutSpecialFunc(teclasEspeciales);
    glutCloseFunc(liberarTexturaA);

    glutIgnoreKeyRepeat(1);

    ultimoTiempo = glutGet(GLUT_ELAPSED_TIME);

    glutTimerFunc(16, actualizar, 0);

    glutMainLoop();

    return 0;
}
