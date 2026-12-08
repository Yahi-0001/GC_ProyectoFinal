#ifndef ARENA_H
#define ARENA_H

/* dimensiones del escenario */
#define TAM_ARENA 30.0f
#define ALTURA_ARENA 5.0f
#define TOTAL_COLUMNAS 4
#define RADIO_COLUMNA 1.0f

/* posiciones x y z de las columnas */
extern const float columnas[TOTAL_COLUMNAS][2];

/* comprueba si una posicion esta libre de paredes y columnas */
int posicionLibreArena(float x,float z,float radio);

/* carga y libera las texturas del escenario */
void cargarTexturasArena(void);
void liberarTexturasArena(void);

/* configura las propiedades de un material */
void materialArena(float r,float g,float b,float brillo);

/* dibuja el escenario completo */
void dibujarArena(void);

#endif
