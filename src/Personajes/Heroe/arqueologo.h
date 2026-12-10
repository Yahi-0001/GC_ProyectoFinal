
#ifndef ARQUEOLOGO_H
#define ARQUEOLOGO_H

typedef enum
{
	REPOSO,
	CAMINAR,
	CORRER,
	SALTAR,
	DISPARAR
} animacionArqueologo;

//texturas
void cargarTexturaA(void);
void liberarTexturaA(void);

//personaje completo y animaciones
void dibujarArqueologo(float x, float y, float z,float rotacion, float tiempo,animacionArqueologo animacion);

#endif
