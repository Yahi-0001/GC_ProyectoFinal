#ifndef VILLANO_ARENA_H
#define VILLANO_ARENA_H

/* carga los vertices, el grafo y la textura del rostro original */
int iniciarVillanoArena(void);

/* dibuja el rostro dentro de la escena sin modificar la camara */
void dibujarRostroArena(int expresion,float mezcla);

/* interpola directamente entre dos expresiones del rostro original */
void dibujarRostroInterpolado(int origen,int destino,float mezcla);

/* libera el grafo y la textura del villano */
void liberarVillanoArena(void);

#endif
