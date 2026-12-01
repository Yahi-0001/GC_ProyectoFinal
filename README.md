# Escape the Maw

Proyecto final de Computación Gráfica. Videojuego 3D de terror, exploración y combate en primera persona desarrollado en C con OpenGL y FreeGLUT.

## Estado del proyecto

- [x] Modelado básico del personaje principal.
- [x] Modelado facial del villano de las fases anteriores.
- [x] Texturizado del arqueólogo.
- [x] Animación de reposo.
- [x] Animación de caminar.
- [x] Animación de correr.
- [x] Animación de saltar.
- [x] Animación de disparar.
- [x] Transformaciones jerárquicas del personaje.
- [x] Iluminación direccional.
- [x] Iluminación puntual.
- [x] Materiales del arqueólogo.
- [x] Proyección en perspectiva.
- [x] Proyección ortográfica.
- [x] Gestión de profundidad.
- [x] Doble buffer.
- [ ] Integración de los personajes.
- [ ] Modelado del laberinto.
- [ ] Cinemáticas.
- [ ] Mecánicas del videojuego.
- [ ] Integración del motor de físicas.
- [ ] Documento final.


# Requerimientos del Proyecto

Se utilizó IA para extraer los puntos con formato Markdown.

## Objetivos - Aplicación práctica

- [ ] Implementar una cinemática de introducción o transición usando keyframes con duración entre 1.5 y 3 minutos.

- [x] **Modelado de personaje principal:** Concepción, modelado y animación de su propio avatar/héroe jugable.

- [ ] **Cierre y evolución del modelo facial (Fase 3):** Consolidar e integrar definitivamente como antagonista principal (Boss/Villano) del juego el modelo de rostro 2D/3D diseñado a partir de la fisonomía del alumno en las Fases 1 y 2, con topología de malla cerrada, vectores normales unitarios, mapeo de textura y deformación por expresiones dinámicas.

- [ ] **Integración visual avanzada:** Implementar un sistema de texturizado integral (escenario, objetos, avatar, villano) y un sistema de cámara dinámica cinematográfica capaz de alternar perspectivas, ángulos y planos.

- [ ] **Manejo de estructuras de datos:** Utilizar eficientemente estructuras de datos como listas, pilas, colas, árboles y grafos, a fin de gestionar adecuadamente la memoria, la lógica del videojuego, la cinemática, las colisiones y la escena.

## Requerimientos MÍNIMOS - Gráficos y modelado 2D/3D

- [x] **Ventanas:** Gestión de ventanas principales, subventanas o menús mediante el ciclo de eventos correspondiente.

- [ ] **Objetos 2D/3D:** Modelar y renderizar un escenario tridimensional delimitado (por ejemplo: arena de combate, laberinto, fortalezas, estación espacial, etc.) y las entidades del juego utilizando primitivas geométricas y mallas poligonales. Con geometría visible y elementos interactivos o decorativos.

### Integración del villano (Fase 3)

- [ ] Geometría con relieve en eje Z (profundidad en nariz, pómulos y mandíbula) basada en la topología de grafos de las fases previas.

- [ ] Cálculo dinámico de vectores normales unitarios en cada faceta triangular para sombreado suave.

- [ ] Deformación geométrica continua (morphing) para al menos cuatro expresiones faciales dinámicas:
  - Neutro.
  - Triste.
  - Feliz.
  - Enojado.
  - Opcionalmente: ataque, ira, derrota, locura, etc.

### Personaje propio (Héroe/Avatar principal)

- [x] Crear y modelar su PROPIO personaje principal.
- [x] Modelado utilizando primitivas geométricas.
- [x] Modelado de cabeza.
- [x] Modelado de torso.
- [x] Modelado de brazos.
- [x] Modelado de piernas.
- [x] Modelado de manos.
- [x] Modelado de sombrero.
- [x] Modelado de mochila.
- [x] Modelado de arma.
- [x] Articulaciones del personaje.
- [x] Animaciones básicas del personaje.

### Texturizado

- [ ] Aplicar texturas tanto a los objetos del entorno como a los personajes.

  - [x] Textura del avatar principal.
  - [x] Textura facial de las fases anteriores del villano.
  - [ ] Textura definitiva del villano.
  - [ ] Texturas del escenario.
  - [ ] Texturas de los objetos interactivos.

### Transformaciones geométricas y jerarquías

- [x] Aplicación compuesta de traslaciones.
- [x] Aplicación compuesta de rotaciones.
- [x] Aplicación compuesta de escalados.
- [x] Modelado jerárquico asistido por pilas matriciales.
- [x] Uso de `glPushMatrix()` y `glPopMatrix()` en elementos articulados.

### Gestión de profundidad

- [x] Activación de la prueba de profundidad (`GL_DEPTH_TEST`).
- [x] Doble buffer (`GLUT_DOUBLE`).
- [x] Uso del buffer de profundidad (`GLUT_DEPTH`).

## Sistemas de iluminación y materiales

### Al menos dos fuentes de luz activas

- [x] Luz ambiental/direccional difusa, global para el escenario.
- [x] Luz puntual/spotlight sobre el villano o el avatar.

### Materiales

- [ ] Asignación de propiedades diferenciadas entre la piel/textura del villano, el personaje principal y el entorno.

  - [x] Material ambiental.
  - [x] Material difuso.
  - [x] Material especular.
  - [x] Propiedades de brillo.
  - [x] Materiales diferenciados del arqueólogo.
  - [ ] Materiales del escenario definitivo.
  - [ ] Integración de materiales en la escena completa.

- [ ] Crear la atmósfera adecuada para la narrativa del videojuego y la cinemática.

## Cinemática y dirección de cámaras

- [ ] **Cinemática:** Secuencia cinemática inicial o previa al combate de mínimo 1.5 minutos y máximo 3 minutos.

- [ ] Control de la cinemática mediante temporizador (`glutTimerFunc`) o reloj a 60 FPS.

- [ ] Interpolación de posiciones de cámara.

- [ ] Interpolación de vértices del rostro.

- [ ] **Cámaras dinámicas:** Transiciones fluidas entre tomas cinematográficas.

  - [ ] Rotación orbital.
  - [ ] Seguimiento del personaje.
  - [ ] Primer plano del rostro del villano.
  - [x] Proyección en perspectiva.
  - [x] Proyección ortográfica.

- [ ] **Subtítulos cinematográficos:** Despliegue en pantalla del contexto narrativo y diálogos del villano mediante proyección ortográfica superpuesta.

## Mecánicas del juego e interacción

### Sistema de control

- [ ] Movimiento fluido del jugador (héroe/avatar) mediante teclado o ratón.

  - [x] Animación de reposo.
  - [x] Animación de caminar.
  - [x] Animación de correr.
  - [x] Animación de saltar.
  - [x] Animación de disparar.
  - [x] Control de animaciones mediante teclado.
  - [ ] Desplazamiento real del personaje.
  - [ ] Control de cámara mediante ratón.
  - [ ] Movimiento en primera persona.

### Detección de colisiones

- [ ] Algoritmos en tiempo real para colisiones del jugador con el escenario.
- [ ] Colisiones con los límites del mapa.
- [ ] Colisiones con objetos.
- [ ] Colisiones de proyectiles.
- [ ] Ataques contra el villano.
- [ ] Integración del motor de físicas Y.A.H.A.I.R.A.

### Condiciones de estado

- [ ] Flujo interactivo que contemple los estados del juego sin caída de la aplicación.

  - [ ] Menú principal.
  - [ ] Cinemática.
  - [ ] Exploración.
  - [ ] Combate.
  - [ ] Pausa del juego completo.
  - [ ] Victoria.
  - [ ] Derrota.

## Interfaz y controles

- [ ] **Pantalla de reproducción/juego:** Espacio de visualización en tiempo real con alternancia fluida entre cinemática y combate.

### Menú principal

- [ ] Iniciar cinemática e historia.
- [ ] Jugar partida directa.
- [ ] Guardar partida (OPCIONAL).
- [ ] Reanudar partida (OPCIONAL).
- [ ] Reiniciar partida (OPCIONAL).
- [ ] Salir de la partida.

### Para la cinemática

- [ ] Reproducir/Reanudar animación.
- [ ] Pausar animación.
- [ ] Reiniciar animación.
- [ ] Salir.

### Nota Bene (Controles y HUD)

- [x] Pausa y reanudación mediante tecla `P` en el prototipo.
- [x] Indicadores de animación en pantalla.
- [x] Visualización de controles del prototipo.
- [ ] Barra de vida.
- [ ] Indicador de tiempo.
- [ ] Indicador de munición.
- [ ] HUD definitivo del videojuego.

## Estructuras de datos

### Listas

- [ ] Utilizarlas para almacenar la secuencia de los frames de las animaciones.
- [ ] Almacenar los ítems activos.
- [ ] Almacenar los objetos que el jugador recoge.
- [ ] Almacenamiento dinámico de proyectiles.

### Pilas

- [ ] Utilizarlas para gestionar el seguimiento de las misiones activas.
- [ ] Gestionar los estados del juego:

  `Menú -> Cinemática -> Juego -> Pausa`

- [ ] Historial de transformaciones mediante una estructura de datos propia.

### Colas

- [ ] Gestionar la secuencia y planificación de escenas a reproducir.
- [ ] Gestionar las escenas pendientes.
- [ ] Gestionar eventos.
- [ ] Gestionar sonidos.
- [ ] Gestionar misiones completadas.

### Árboles

Utilizarlos para representar relaciones jerárquicas.

- [ ] **(OPCIONAL)** La estructura esquelética del personaje principal, donde cada nodo del árbol representa una articulación y sus hijos las articulaciones dependientes, de modo que su movimiento o transformación afecte a todas las articulaciones dependientes.

  Ejemplo:

  `Hueso del brazo -> Hueso del antebrazo -> Huesos de la mano`

- [ ] La jerarquía de la escena, gestionando cómo los objetos se relacionan y transforman entre sí.

- [ ] Las opciones de diálogo en las conversaciones de los personajes.

  Cada nodo del árbol representa una opción de diálogo; el nodo raíz es la primera pregunta y sus hijos son las posibles respuestas, creando ramas que llevan a nuevas escenas.

- [ ] Árboles de decisión para los acertijos del laberinto.

### Grafos

- [x] Conectividad de la malla facial tridimensional del villano mediante grafos de las fases anteriores.
- [ ] Grafo de rutas de navegación del laberinto (si se utiliza).

## Arquitectura gráfica

Elegir una de las siguientes modalidades:

- [x] A. OpenGL/FreeGLUT.
- [ ] B. raylib.
- [ ] C. raylib + OpenGL.

Modalidad seleccionada: **OpenGL/FreeGLUT**.

Se contempla utilizar el motor de físicas Y.A.H.A.I.R.A. como apoyo para el movimiento, las colisiones y las interacciones del videojuego.

## Repositorio y entrega

### Plataforma de entrega

- [ ] Recepción oficial mediante MICROSOFT TEAMS.
- [ ] Adjuntar el enlace al repositorio de GitHub o GitLab.
- [ ] Adjuntar la liga a Google Drive.
- [ ] Incluir el PDF del documento final.
- [ ] Incluir el archivo `.zip` del proyecto completo.
- [ ] Otorgar todos los permisos correspondientes.

### Colaborador

- [ ] Enviar invitación como colaborador (con todos los permisos) a uno de los siguientes usuarios:

  - GitHub: `@yberumend` (YBD).
  - GitLab: `@berumen.uv` (YBD).

### Estructura OBLIGATORIA del repositorio

- [ ] `src`: Código fuente (`.c`, `.cpp`, `.h`).
- [ ] `assets`: Texturas, modelos y shaders.
- [ ] `doc`: Documento final en PDF y diagramas de la arquitectura.
- [ ] `bin` o `build`: Scripts y archivos de compilación.
- [ ] `README.md`: Instrucciones definitivas de clonación, dependencias, compilación y controles.

Estructura final propuesta:

```text
GC_ProyectoFinal/
├── src/
│   ├── Personajes/
│   │   ├── Heroe/
│   │   └── Villano/
│   ├── Escenario/
│   ├── Cinematicas/
│   ├── Estructuras/
│   ├── Fisicas/
│   ├── Interfaz/
│   └── main.c
├── assets/
│   ├── texturas/
│   ├── modelos/
│   └── sonidos/
├── doc/
├── build/
├── Makefile
└── README.md
```

### Estructura OBLIGATORIA de Google Drive

- [ ] Carpeta principal: `ProyectoFinalGC_Apellidos_Nombres/`.
- [ ] `CódigoCompleto/ProyectoFinal_Iniciales.zip`.
- [ ] `Recursos/` (texturas, librerías dinámicas, audios, etc.).
- [ ] `DoctoFinalGC_Iniciales.pdf`.

---

# Evaluación y Nota Bene

## Evaluación Primera PARTE

100 puntos = 20% de la calificación FINAL.

| Estado | Criterio | Puntos |
| --- | --- | --- |
| Pendiente | Integración y calidad del rostro fase 3 - El Villano | 10 |
| Implementado | Personaje principal | 10 |
| Pendiente | Secuencia cinemática y animación | 15 |
| Pendiente | Mecánicas de juego, colisiones y control | 15 |
| Parcial | Estructuras de datos | 15 |
| Parcial | Gráficos, texturizado, iluminación y cámaras | 20 |
| Parcial | Interfaz de usuario y menús | 10 |
| Pendiente | Documentación | 5 |
| | **Total** | **100** |

### Criterios de evaluación

- [ ] **Integración y calidad del rostro fase 3 - El Villano (10 puntos):** Topología 3D anatómica, normales unitarias, textura facial y deformación de expresiones dinámicas.

- [x] **Personaje principal (10 puntos):** Modelado del avatar principal con textura.

- [ ] **Secuencia cinemática y animación (15 puntos):** Duración de 1.5 a 3 minutos, tomas dinámicas de cámara, fluidez temporal e integración de subtítulos.

- [ ] **Mecánicas de juego, colisiones y control (15 puntos):** Jugabilidad 2D/3D, desplazamiento interactivo del avatar, colisiones precisas, controles fluidos y transiciones de estados/condiciones de juego.

- [ ] **Estructuras de datos (15 puntos):** Implementación justificada de listas, pilas, colas, árboles y grafos.

- [ ] **Gráficos, texturizado, iluminación y cámaras (20 puntos):** Conmutación perspectiva/ortográfica, doble buffer, iluminación compuesta, correcta aplicación de texturas en personajes y escenarios, dos fuentes de luz activas, materiales reactivos y Z-Buffer.

- [ ] **Interfaz de usuario y menús (10 puntos):** Menú principal, pausa, barra de vida e indicadores en pantalla (HUD).

- [ ] **Documentación (5 puntos):** Informe completo, diagramas técnicos y formato APA. La documentación debe ser clara, concisa y completa.

## Evaluación Segunda PARTE

100 puntos = 15% de la calificación FINAL.

PRESENTACIÓN INDIVIDUAL.

- [ ] Duración: 30 minutos.
- [ ] Presentación oral clara comunicando de forma efectiva los aspectos más relevantes del proyecto.
- [ ] Exposición y ejecución en vivo de la cinemática.
- [ ] Demostración de las tomas de cámara dinámica.
- [ ] Demostración del videojuego (gameplay con el personaje principal y el enfrentamiento con el villano).
- [ ] Explicación de las decisiones de diseño.
- [ ] Explicación de la narrativa.
- [ ] Explicación de la composición cinematográfica.
- [ ] Explicación de la temática del videojuego.
- [ ] Explicación de los desafíos enfrentados durante el desarrollo.
- [ ] Realizar modificaciones en tiempo real (Live Coding) a fin de validar el dominio técnico del proyecto.

## Nota Bene

- [ ] La cinemática debe reproducirse de manera fluida y sin errores críticos.
- [ ] El juego debe funcionar correctamente, sin errores críticos.
- [ ] El código incluye comentarios, es limpio, bien estructurado y fácil de entender.
- [ ] Se debe demostrar el uso eficiente de las estructuras de datos y algoritmos utilizados.
- [ ] Se debe cumplir con todos los requisitos establecidos.
- [ ] (Opcional) Ampliar y personalizar el proyecto según sus intereses y conocimientos.

---

# Requerimientos del Documento

## Portada

- [ ] Portada institucional.

## Introducción

- [ ] Introducción clara y concisa.
- [ ] Objetivos del proyecto.
- [ ] Alcance del proyecto.

## Requisitos

- [ ] Requisitos funcionales.
- [ ] Requisitos no funcionales.

## Diseño

- [ ] Arquitectura utilizada.
- [ ] Diagrama general del sistema.
- [ ] Topología del rostro.
- [ ] Explicación de los algoritmos.
- [ ] Diagramas de las estructuras de datos utilizadas.

## Implementación

- [ ] Explicación del código.
- [ ] Explicación de las librerías gráficas.
- [ ] Explicación de los algoritmos matemáticos utilizados.
- [ ] Explicación de las texturas.
- [ ] Explicación de las herramientas utilizadas.

## Resultados

- [ ] Capturas de pantalla del personaje principal.
- [ ] Capturas de pantalla del villano.
- [ ] Capturas de pantalla de la cinemática.
- [ ] Capturas de pantalla de la iluminación.
- [ ] Capturas de pantalla de las texturas.
- [ ] Capturas de pantalla del combate.

## Manual de usuario

- [ ] Guía operativa de menús.
- [ ] Mapeo de controles del juego.
- [ ] Incluir imágenes.

## Conclusiones

- [ ] Logros técnicos.
- [ ] Desafíos.
- [ ] Limitaciones.

## Referencias

- [ ] Referencias en formato APA.

## Criterios de entrega y evaluación (5 puntos)

- [ ] La documentación debe ser clara, concisa y completa.
- [ ] Incluir informe completo.
- [ ] Incluir diagramas técnicos.
- [ ] Utilizar formato APA.
- [ ] Incluir el documento final en PDF y diagramas de la arquitectura en la carpeta `doc/` del repositorio.
- [ ] Incluir el PDF en Google Drive nombrado como `DoctoFinalGC_Iniciales.pdf` dentro de `ProyectoFinalGC_Apellidos_Nombres/`.

---

# Idea del Proyecto: Escape the Maw

## Datos generales y arquitectura base

- [x] **Título del proyecto:** Escape the Maw.
- [x] **Selección de tecnología gráfica:** OpenGL/FreeGLUT.
- [x] **Lenguaje de programación:** C.
- [x] Separación de los personajes en carpetas independientes.
- [ ] Integración del motor de físicas Y.A.H.A.I.R.A.

## Contexto, personajes y narrativa

Escape the Maw es un videojuego tridimensional de terror, exploración y combate en primera persona.

El protagonista es un arqueólogo que se adentra en un laberinto, donde deberá resolver acertijos y encontrar la salida mientras es perseguido por una cabeza monstruosa devoradora de personas.

El jugador tendrá un tiempo limitado para escapar. Al finalizar el recorrido deberá enfrentarse a la criatura para lograr sobrevivir.

### Personaje principal (Héroe/Avatar)

Arqueólogo con habilidades de defensa, visible durante las cinemáticas y las vistas del mapa.

Durante la exploración, la cámara estará configurada en primera persona, representando los ojos del jugador.

- [x] Modelado del arqueólogo.
- [x] Sombrero.
- [x] Mochila.
- [x] Camisa.
- [x] Pantalones.
- [x] Botas.
- [x] Arma.
- [x] Texturizado.
- [x] Materiales.
- [x] Articulaciones.
- [x] Animaciones básicas.
- [ ] Cámara en primera persona.
- [ ] Integración del personaje con el escenario.
- [ ] Movimiento mediante físicas.
- [ ] Colisiones.

### Antagonista (Jefe Final)

Cabeza devoradora de personas basada en el modelo facial 3D desarrollado durante las fases anteriores.

La criatura acecha al jugador durante el recorrido y actúa como jefe final al salir del laberinto.

- [x] Modelo facial inicial.
- [x] Uso de grafos en la malla facial.
- [x] Texturizado facial previo.
- [x] Expresiones faciales de las fases anteriores.
- [ ] Cierre definitivo de la malla.
- [ ] Perfeccionamiento del modelo tridimensional.
- [ ] Morphing continuo de expresiones.
- [ ] Animación de movimiento.
- [ ] Animación de ataque.
- [ ] Animación de derrota.
- [ ] Comportamiento de persecución.
- [ ] Barra de vida del villano.
- [ ] Integración como jefe final.

### Flujo de progresión

- [ ] El jugador inicia visualizando el mapa del laberinto.
- [ ] El arqueólogo se adentra en el laberinto.
- [ ] El jugador resuelve acertijos contra reloj.
- [ ] La cabeza malvada se acerca progresivamente.
- [ ] El arqueólogo encuentra la salida.
- [ ] El jugador se enfrenta al jefe final.
- [ ] El juego finaliza con una condición de victoria o derrota.

## Ambientación y estética

### Estilo visual

Estética tipo película estadounidense ambientada en México, utilizando una iluminación y paleta de colores en tonos café y terrosos.

- [x] Selección de colores terrosos para el arqueólogo.
- [x] Iluminación cálida en el prototipo.
- [ ] Aplicar la estética visual al escenario completo.
- [ ] Implementar la atmósfera de terror.
- [ ] Implementar iluminación ambiental definitiva.

### Escenario

Laberinto tridimensional con paredes de ladrillos cafés y una atmósfera acorde con la narrativa.

- [ ] Diseñar el mapa del laberinto.
- [ ] Implementar una matriz para representar el laberinto.
- [ ] Modelar las paredes.
- [ ] Modelar el suelo.
- [ ] Modelar el techo.
- [ ] Aplicar textura de ladrillos.
- [ ] Aplicar textura al suelo.
- [ ] Agregar objetos decorativos.
- [ ] Agregar objetos interactivos.
- [ ] Implementar entradas y salidas.
- [ ] Implementar zonas de acertijos.
- [ ] Implementar zona de combate final.
- [ ] Implementar colisiones con el escenario.

### Vista de mapa

- [ ] Permitir que el jugador consulte el mapa del laberinto.
- [ ] Mostrar la posición actual del jugador.
- [ ] Utilizar una vista ortográfica para visualizar el mapa.
- [ ] Alternar entre la vista del mapa y la cámara en primera persona.
- [ ] Implementar vistas limitadas del mapa para niveles posteriores (OPCIONAL).

## Mecánicas de juego y reglas

### Acciones básicas del jugador (mínimo 3)

#### Caminar

- [x] Animación de caminar.
- [ ] Desplazamiento real.
- [ ] Colisiones con el escenario.

#### Correr

- [x] Animación de correr.
- [ ] Desplazamiento fluido en primera persona.
- [ ] Integración con el motor de físicas.

#### Saltar

- [x] Animación de salto.
- [ ] Aplicación de gravedad.
- [ ] Detección del suelo.
- [ ] Colisiones durante el salto.

#### Disparar

- [x] Modelado del arma.
- [x] Animación de disparo.
- [ ] Generación de proyectiles.
- [ ] Detección de impactos.
- [ ] Aplicación de daño al villano.

### Sistema de acertijos y tiempo

- [ ] Implementar acertijos dentro del laberinto.
- [ ] Implementar árboles de decisión.
- [ ] Implementar temporizador.
- [ ] Mostrar el tiempo restante en pantalla.
- [ ] Validar las respuestas de los acertijos.
- [ ] Permitir avanzar al resolver correctamente un acertijo.
- [ ] Hacer que la cabeza malvada se acerque conforme avanza el tiempo.

### Condición de derrota

El jugador cuenta únicamente con una vida.

Si se agota el tiempo resolviendo los acertijos o intentando salir del laberinto, la cabeza alcanza y devora al personaje.

- [ ] Sistema de una sola vida.
- [ ] Detectar cuando se agota el tiempo.
- [ ] Detectar cuando el villano alcanza al personaje.
- [ ] Activar cinemática de derrota.
- [ ] Mostrar pantalla de Game Over.
- [ ] Permitir reiniciar la partida.

### Condición de victoria

El jugador deberá salir del laberinto y enfrentar al jefe final, disparándole para reducir su barra de vida hasta derrotarlo.

- [ ] Detectar la salida del laberinto.
- [ ] Activar combate final.
- [ ] Implementar vida del jefe final.
- [ ] Reducir vida mediante impactos.
- [ ] Detectar derrota del villano.
- [ ] Activar cinemática de victoria.
- [ ] Mostrar pantalla de victoria.

## Cinemáticas específicas del proyecto

### Cinemática de introducción / amenaza

Mostrar el mapa del laberinto, la entrada del arqueólogo y a la cabeza malvada saltando, golpeando las paredes y gritando.

- [ ] Mostrar mapa del laberinto.
- [ ] Presentar al arqueólogo.
- [ ] Animar entrada del arqueólogo.
- [ ] Presentar al villano.
- [ ] Animar saltos del villano.
- [ ] Animar golpes contra las paredes.
- [ ] Animar expresiones faciales.
- [ ] Agregar movimientos de cámara.
- [ ] Agregar subtítulos.
- [ ] Implementar keyframes.
- [ ] Cumplir duración de 1.5 a 3 minutos.

### Cinemática de derrota (Game Over)

Simular que la cabeza se come/devora al personaje cuando se acaba el tiempo, además de rugir y hacer temblar el escenario al ganar el villano.

- [ ] Animar acercamiento del villano.
- [ ] Animar derrota del arqueólogo.
- [ ] Animar apertura de boca del villano.
- [ ] Simular que la cabeza devora al personaje.
- [ ] Implementar rugido del villano.
- [ ] Implementar temblor del escenario.
- [ ] Mostrar pantalla de derrota.

### Cinemática de victoria

Al vaciar la barra de vida del jefe final, animar que la cabeza grite, explote y se desintegre.

- [ ] Detectar que la vida del villano llega a cero.
- [ ] Animar expresión de derrota.
- [ ] Animar grito del villano.
- [ ] Implementar efecto de explosión.
- [ ] Implementar desintegración.
- [ ] Animar victoria del arqueólogo.
- [ ] Mostrar pantalla de victoria.

## Alcances y limitaciones

### Alcances (Entrega funcional)

- [ ] Un nivel de laberinto completo y jugable con acceso libre al mapa.
- [ ] Acertijos funcionales integrados en el recorrido, estructurados mediante árboles de decisión.
- [ ] Enfrentamiento final funcional contra la cabeza 3D con barra de vida y disparos.
- [ ] Cinemática de introducción.
- [ ] Cinemática de derrota.
- [ ] Cinemática de victoria.
- [ ] Integración de las estructuras de datos solicitadas.
- [ ] Integración de los personajes, escenario, físicas e interfaz.

### Limitaciones (Control de alcance)

- Mantener los acertijos con una complejidad sencilla para asegurar su funcionamiento dentro del tiempo de desarrollo.

- Limitar la entrega inicial a un nivel jugable y un jefe final.

- Dejar los tres niveles planeados y las vistas restringidas del mapa como expansión futura si alcanza el tiempo.

- Implementar un combate final sencillo y funcional, con posibilidad de hacerlo más elaborado si sobra tiempo antes de la entrega.

---

# Plan de desarrollo

## Fase 1 - Personajes

- [x] Recuperar el modelo facial del villano.
- [x] Separar los personajes en carpetas independientes.
- [x] Modelar al arqueólogo.
- [x] Texturizar al arqueólogo.
- [x] Implementar materiales del arqueólogo.
- [x] Implementar animaciones básicas del arqueólogo.
- [ ] Verificar compilación y funcionamiento definitivo del arqueólogo.
- [ ] Perfeccionar el modelo del villano.
- [ ] Completar las animaciones del villano.
- [ ] Integrar ambos personajes en una misma escena.

## Fase 2 - Escenario

- [ ] Diseñar el laberinto.
- [ ] Implementar la matriz del mapa.
- [ ] Modelar paredes, suelo y techo.
- [ ] Aplicar texturas.
- [ ] Implementar iluminación.
- [ ] Agregar objetos interactivos.
- [ ] Implementar vista del mapa.

## Fase 3 - Físicas y mecánicas

- [ ] Integrar el motor Y.A.H.A.I.R.A.
- [ ] Implementar movimiento en primera persona.
- [ ] Implementar colisiones.
- [ ] Implementar gravedad y salto.
- [ ] Implementar disparos.
- [ ] Implementar acertijos.
- [ ] Implementar temporizador.
- [ ] Implementar combate final.

## Fase 4 - Cinemáticas

- [ ] Implementar estructuras de datos para keyframes.
- [ ] Implementar interpolaciones.
- [ ] Implementar cámaras dinámicas.
- [ ] Implementar subtítulos.
- [ ] Crear cinemática de introducción.
- [ ] Crear cinemática de derrota.
- [ ] Crear cinemática de victoria.

## Fase 5 - Interfaz

- [ ] Crear menú principal.
- [ ] Crear sistema de estados.
- [ ] Crear HUD.
- [ ] Crear barra de vida del villano.
- [ ] Crear indicador de tiempo.
- [ ] Crear pantalla de pausa.
- [ ] Crear pantalla de victoria.
- [ ] Crear pantalla de derrota.

## Fase 6 - Integración y entrega

- [ ] Integrar todos los módulos.
- [ ] Realizar pruebas.
- [ ] Corregir errores.
- [ ] Optimizar el videojuego.
- [ ] Organizar la estructura final del repositorio.
- [ ] Actualizar README.md.
- [ ] Elaborar documento final.
- [ ] Preparar presentación.
- [ ] Realizar entrega en Microsoft Teams.

---

## Consideraciones sobre el progreso

Las casillas marcadas con [x] corresponden a funcionalidades implementadas a nivel de código o avances realizados durante las fases anteriores.

Las funcionalidades parcialmente desarrolladas permanecen sin marcar hasta completar su integración.

Las marcas de los criterios de evaluación representan avances técnicos y no una calificación otorgada por el docente.

La compilación definitiva del arqueólogo y la integración completa del videojuego todavía están pendientes de verificación.
