# Escape the Maw - puertas y cuenta regresiva

## Instalacion (Windows / MinGW64)

Conserva la arena con el rostro original y las esferas que ya funciona. Haz una copia de seguridad de tus cambios antes de sustituir archivos.

El ZIP contiene los archivos completos de Escenarios y solamente un main.c actualizado de Arena (boton Regresar). Copia ambas carpetas sobre las existentes en la raiz del proyecto, sin borrar los demas archivos de Arena ni Personajes.

Se necesita la version de Arena que contiene villanoArena.c, villanoArena.h y el Makefile que compila Rostro.c, Grafo.c y Textura.c. El laberinto ahora reutiliza ese renderizador. Si no carga coordenadas.txt, se usa una cabeza provisional de respaldo.

Desde la raiz del repositorio:

```bash
cd Escenarios
make clean
make run
```

`make run` compila el laberinto y comprueba/compila la arena. Ambos niveles abren Arena.exe al llegar a su salida desbloqueada. Son dos ejecutables: el laberinto oculta su ventana y espera a que la arena termine. El boton Regresar de la arena, L o Esc cierran esa ventana y devuelven al selector. Si ejecutas Arena.exe por separado, el boton solo cierra la arena. No es aun la integracion final con un unico main.

## Controles

W/S: avanzar/retroceder. A/D: movimiento lateral. Flechas: girar/avanzar. E: interactuar cerca de la puerta dorada o reliquia. 1/2/3 o clic: responder. M: mapa nivel 1. P: pausa. R: reiniciar. L o boton Regresar: selector. F1/F2: empezar un nivel. Esc: salir.

## Tiempo y dificultad

- Cada puerta: 60 segundos desde el inicio del nivel o desde la puerta anterior. El contador sigue corriendo durante las preguntas. Despues de la ultima puerta hay otros 60 segundos para alcanzar la salida.
- Error: pierde 15 segundos, tambien desde el primer error. Si llega a cero, derrota. En nivel 1 hay ademas un limite global de 5 minutos y las penalizaciones cuentan para ambos relojes.
- La cabeza comienza detras del jugador y se mueve a 0.35 unidades/s (nivel 0) o 0.65 (nivel 1), contra 4 unidades/s del jugador. Tiene 3/2 segundos de ventaja inicial el jugador. La cabeza espera si estas respondiendo o a distancia segura cerca de la puerta (2.2 unidades), pero el reloj no se detiene. Fuera de esa zona puede alcanzarte. P pausa toda la partida.
- Una puerta cerrada ocupa su celda y bloquea al jugador y al enemigo. E funciona desde la celda vecina cuando estas cerca. Al resolverla, la celda queda transitable y se marca de verde. La salida azul del mapa solo se abre al completar todos los acertijos.

## Respuestas

Nivel 0 - Pruebas porque Yahaira no sabe jugar / Extra, mega, duper facil:
1. Brujula (1).
2. Un mapa (1).

Nivel 1 - Facil:
1. Brocha (2).
2. Un agujero (2).
3. Palancas: derecha, izquierda, centro (3, 1, 2; opciones de texto, no simbolos).
4. Altar: recoge las tres reliquias con E y activa el altar con E.

Pruebas: logica de puertas, alcance de salidas, respuestas, reliquias y movimiento enemigo verificadas con GCC. Sintaxis de los dos main revisada con declaraciones auxiliares de GL, no con una instalacion real de FreeGLUT. Pendientes: comprobar los graficos, clics y cambio de ejecutable en Windows.
