#ifndef VILLANO_ARENA_H
#define VILLANO_ARENA_H


int iniciarVillanoArena(void);// carga los vertices, el grafo y la textura del rostro original
void dibujarRostroArena(int expresion,float mezcla);// dibuja el rostro dentro de la escena sin modificar la camara 
void liberarVillanoArena(void);// libera el grafo y la textura del villano

#endif
