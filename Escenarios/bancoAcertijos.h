#ifndef BANCO_ACERTIJOS_H
#define BANCO_ACERTIJOS_H

typedef struct
{
	const char *pregunta;
	const char *opciones[3];
	int correcta;
} Pregunta;

/* extrae una pregunta sin repetir hasta agotar el banco */
const Pregunta *siguientePregunta(void);

#endif
