# Escape the Maw

## Datos del proyecto

- Autora: Yahaira García Martínez
- Universidad Veracruzana
- Ingeniería Informática
- Experiencia educativa: Graficación
- Proyecto final

## Descripción

Escape the Maw es un videojuego tridimensional de aventura,
exploración y combate, desarrollado en lenguaje C con OpenGL.

El jugador controla a un arqueólogo que debe recorrer laberintos,
resolver acertijos, escapar del villano y enfrentarlo en una arena
de combate.

El videojuego incorpora cinemáticas que narran la historia del
villano y su transformación.

## Tecnologías utilizadas

- Lenguaje C
- OpenGL
- FreeGLUT
- GLU
- GCC
- GNU Make
- MSYS2 MINGW64
- Motor YAHAIRA
- Git y GitHub

## Técnicas de graficación

- Modelado tridimensional.
- Mallas triangulares.
- Normales unitarias.
- Iluminación direccional y puntual.
- Materiales y texturas.
- Transformaciones geométricas.
- Morphing facial.
- Interpolación y animación.
- Cámaras y cinemáticas.
- Proyección en perspectiva y ortográfica.
- Doble buffer y prueba de profundidad.
- Detección de colisiones.

## Estructuras de datos

- Listas enlazadas: administración de proyectiles.
- Pilas: administración de estados del videojuego.
- Colas: organización de cinemáticas.
- Árboles: organización de acertijos.
- Grafos: conexiones de la malla facial.

## Organización del proyecto

    GC_ProyectoFinal/
    ├── src/
    │   ├── Arena/
    │   ├── Escenarios/
    │   ├── Estructuras/
    │   ├── Graficos/
    │   ├── Historia/
    │   ├── Interfaz/
    │   ├── Motor/
    │   └── Personajes/
    ├── assets/
    │   ├── Configuracion/
    │   └── Modelos/
    ├── doc/
    │   └── DoctoFinalGC_YGM.pdf
    ├── build/
    │   └── Makefile
    ├── .gitignore
    └── README.md

## Dependencias

Para compilar el videojuego se necesita MSYS2 MINGW64,
GCC, GNU Make, FreeGLUT, OpenGL y el motor YAHAIRA.

Instalación de las herramientas en MSYS2:

    pacman -S --needed make mingw-w64-x86_64-gcc mingw-w64-x86_64-freeglut

## Clonación del proyecto

Desde Git Bash:

    git clone https://github.com/Yahi-0001/GC_ProyectoFinal.git
    git clone https://github.com/Judacio500/YAH-MVP-TEMP.git

Ambos repositorios deben permanecer en la misma carpeta:

    Proyecto/
    ├── GC_ProyectoFinal/
    └── YAH-MVP-TEMP/

## Compilación y ejecución

Abrir MSYS2 MINGW64 y ubicarse dentro de GC_ProyectoFinal.

Compilar:

    make -C build all

Ejecutar el videojuego:

    make -C build run

Limpiar la compilación:

    make -C build clean

Los ejecutables se generan automáticamente dentro de sus
respectivos módulos. No se incluyen en el control de versiones.

## Controles del videojuego

| Tecla | Acción |
|-------|--------|
| W o flecha arriba | Avanzar |
| S o flecha abajo | Retroceder |
| A | Desplazamiento lateral izquierdo |
| D | Desplazamiento lateral derecho |
| Flecha izquierda | Girar a la izquierda |
| Flecha derecha | Girar a la derecha |
| F1 | Seleccionar nivel 0 |
| F2 | Seleccionar nivel 1 |
| P | Pausar o reanudar |
| R | Reiniciar |
| M | Mostrar u ocultar mapa del nivel 1 |
| Espacio | Disparar en la arena |
| ESC | Salir o regresar según el estado |

## Características del videojuego

- Menú principal.
- Selección de niveles.
- Dos niveles de laberinto.
- Acertijos interactivos.
- Cinemáticas narrativas.
- Villano con expresiones faciales.
- Arena de combate.
- Sistema de vida y proyectiles.
- Estados de victoria y derrota.

## Documentación

La documentación técnica y el manual de usuario se encuentran
en la carpeta doc, dentro del archivo DoctoFinalGC_YGM.pdf.

## Repositorio

https://github.com/Yahi-0001/GC_ProyectoFinal

Proyecto académico desarrollado para la experiencia educativa
de Graficación de la Universidad Veracruzana.
