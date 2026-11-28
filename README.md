# Requerimientos del Proyecto (se utilizó IA para extraer los puntos con formato markdown)

## Objetivos - Aplicación práctica
- [ ] Demostrar la comprensión y aplicación de los conceptos de graficación por computadora en C con OpenGL vistos durante el semestre.
- [ ] **Creación de un videojuego interactivo 2D/3D con cinemática:** Desarrollar un videojuego 2D/3D que integre de forma obligatoria una cinemática de introducción o transición usando keyframes con duración entre 1.5 y 3 minutos.
- [ ] **Modelado de personaje principal:** Concepción, modelado y animación de su propio avatar/héroe jugable.
- [ ] **Cierre y evolución del modelo facial (Fase 3):** Consolidar e integrar definitivamente como antagonista principal (Boss/Villano) del juego el modelo de rostro 2D/3D diseñado a partir de la fisonomía del alumno en las Fases 1 y 2, con topología de malla cerrada, vectores normales unitarios, mapeo de textura y deformación por expresiones dinámicas.
- [ ] **Integración visual avanzada:** Implementar un sistema de texturizado integral (escenario, objetos, avatar, villano) y un sistema de cámara dinámica cinematográfica capaz de alternar perspectivas, ángulos y planos.
- [ ] **Manejo de estructuras de datos:** Utilizar eficientemente estructuras de datos como listas, pilas, colas, árboles y grafos, a fin de gestionar adecuadamente la memoria, la lógica del videojuego, la cinemática, las colisiones y la escena.

## Requerimientos MÍNIMOS - Gráficos y modelado 2D/3D
- [ ] **Ventanas:** Gestión de ventanas principales, sub-ventanas o menús mediante el ciclo de eventos correspondiente.
- [ ] **Objetos 2D/3D:** Modelar y renderizar un escenario tridimensional delimitado (por ejemplo: arena de combate, laberinto, fortalezas, estación espacial, etc.) y las entidades del juego utilizando primitivas geométricas y mallas poligonales. Con geometría visible y elementos interactivos o decorativos.
- **Integración del villano (Fase 3):**
  - [ ] Geometría con relieve en eje Z (profundidad en nariz, pómulos y mandíbula) basada en la topología de grafos de las fases previas.
  - [ ] Cálculo dinámico de vectores normales unitarios en cada faceta triangular para sombreado suave.
  - [ ] Deformación geométrica continua (morphing) para al menos cuatro expresiones faciales dinámicas (neutro, triste, feliz, enojado; pueden agregar ataque, ira, derrota, locura, etc.).
- [ ] **Personaje propio (Héroe/Avatar principal):** Crear y modelar su PROPIO personaje principal.
- [ ] **Texturizado:** Aplicar texturas tanto a los objetos del entorno como a los personajes (avatar principal y rostro del villano).
- [ ] **Transformaciones geométricas y jerarquías:** Aplicación compuesta de traslaciones, rotaciones y escalados, implementando modelado jerárquico asistido por pilas matriciales (`glPushMatrix` / `glPopMatrix`) en elementos articulados.
- [ ] **Gestión de profundidad:** Activación de la prueba de profundidad (`GL_DEPTH_TEST`) y doble buffer (`GLUT_DOUBLE`) para evitar oclusiones incorrectas y parpadeos.

## Sistemas de iluminación y materiales
- **Al menos dos fuentes de luz activas:**
  - [ ] Luz ambiental/direccional difusa, global para el escenario.
  - [ ] Luz puntual/spotlight sobre el villano o el avatar.
- [ ] **Materiales:** Asignación de propiedades (ambiental, difusa, especular y brillo) diferenciadas entre la piel/textura del villano, el personaje principal y el entorno.
- [ ] Crear la atmósfera adecuada para la narrativa del videojuego y la cinemática.

## Cinemática y dirección de cámaras
- [ ] **Cinemática:** Secuencia cinemática inicial o previa al combate de mínimo 1.5 minutos y máximo 3 minutos. Controlada mediante temporizador (`glutTimerFunc`) o reloj a 60FPS, con interpolación de posiciones de cámara y vértices del rostro.
- [ ] **Cámaras dinámicas:** Transiciones fluidas entre tomas cinematográficas (por ejemplo rotación orbital, seguimiento, primer plano al rostro del villano, etc.), con proyección en perspectiva.
- [ ] **Subtítulos cinematográficos:** Despliegue en pantalla del contexto narrativo y diálogos del villano mediante proyección ortográfica superpuesta.

## Mecánicas del juego e interacción
- [ ] **Sistema de control:** Movimiento fluido del jugador (héroe/avatar) mediante teclado o ratón.
- [ ] **Detección de colisiones:** Algoritmos en tiempo real para colisiones del jugador con el escenario (límites de mapa) y ataques contra el villano.
- [ ] **Condiciones de estado:** Flujo interactivo que contemple los estados del juego (menú principal, combate, pausa, victoria, derrota, etc.), sin caída de la aplicación.

## Interfaz y controles
- [ ] **Pantalla de reproducción/juego:** Espacio de visualización en tiempo real con alternancia fluida entre cinemática y combate.
- **Menú principal (interfaz inicial con las opciones):**
  - [ ] Iniciar cinemática e historia.
  - [ ] Jugar partida directa.
  - [ ] Guardar partida (OPCIONAL).
  - [ ] Reanudar partida (OPCIONAL).
  - [ ] Reiniciar partida (OPCIONAL).
  - [ ] Salir de la partida.
- **Para la cinemática:**
  - [ ] Reproducir/Reanudar animación.
  - [ ] Pausar animación.
  - [ ] Reiniciar animación.
  - [ ] Salir.
- [ ] **Nota Bene (Controles y HUD):** Pausa y reanudación mediante tecla `P`. Incluir barra de vida e indicadores en pantalla (HUD).

## Estructuras de datos
- [ ] **Listas:** Utilizarlas para almacenar la secuencia de los frames de las animaciones, los ítems activos, los objetos que el jugador recoge, almacenamiento dinámico de proyectiles, etc.
- [ ] **Pilas:** Utilizarlas para gestionar el seguimiento de las misiones activas, los estados del juego: `Menú -> Cinemática -> Juego -> Pausa`, así como para el historial de transformaciones.
- [ ] **Colas:** Utilizarlas para gestionar la secuencia y planificación de escenas a reproducir, es decir, de las escenas pendientes, así como los eventos, sonidos, misiones completadas, etc.
- **Árboles (utilizarlos para representar relaciones jerárquicas):**
  - [ ] *(OPCIONAL)* La estructura esquelética del personaje principal, donde cada nodo del árbol representa una articulación (zona en donde se unen los huesos) y sus hijos las articulaciones dependientes, de modo que su movimiento o transformación afecte a todas las articulaciones dependientes (ej. hueso del brazo -> hueso del antebrazo -> huesos de la mano).
  - [ ] La jerarquía de la escena, gestionando cómo los objetos se relacionan y transforman entre sí.
  - [ ] Las opciones de diálogo en las conversaciones de los personajes (cada nodo del árbol representa una opción de diálogo; el nodo raíz es la primera pregunta y sus hijos son las posibles respuestas, creando ramas que llevan a nuevas escenas, como los ejemplos de Bilbo o Gandalf).
- [ ] **Grafos:** Conectividad de la malla facial tridimensional del villano y/o grafo de rutas de navegación.

## Arquitectura gráfica
- [ ] **Elegir modalidad:**
  - A. OpenGL/FreeGLUT.
  - B. raylib.
  - C. raylib + OpenGL.

## Repositorio y entrega
- [ ] **Plataforma de entrega:** Recepción oficial mediante MICROSOFT TEAMS, adjuntando el enlace al repositorio de GitHub o GitLab y la liga a Google Drive (debe incluir el PDF del documento final y el `.zip` del proyecto completo) con todos los permisos.
- [ ] **Colaborador:** Enviar invitación como colaborador (con todos los permisos) a uno de los siguientes repositorios:
  - GitHub: `@yberumend` (YBD)
  - GitLab: `@berumen.uv` (YBD)
- **Estructura OBLIGATORIA del repositorio:**
  - [ ] `src`: Código fuente (`.c`, `.cpp`, `.h`).
  - [ ] `assets`: Texturas, modelos y shaders.
  - [ ] `doc`: Documento final en PDF y diagramas de la arquitectura.
  - [ ] `bin` o `build`: Scripts y archivos de compilación.
  - [ ] `README.md`: Instrucciones de clonación, dependencias, compilación y controles.
- **Estructura OBLIGATORIA de Google Drive:**
  - [ ] Carpeta principal: `ProyectoFinalGC_Apellidos_Nombres/`
  - [ ] `CódigoCompleto/ProyectoFinal_Iniciales.zip`
  - [ ] `Recursos/` (texturas, librerías dinámicas, audios, etc.)
  - [ ] `DoctoFinalGC_Iniciales.pdf`

## Evaluación y Nota Bene (Qué cumplir y presentar)
- **Evaluación Primera PARTE (100 puntos = 20% de la calificación FINAL):**
  - [ ] **Integración y calidad del rostro fase 3 - El Villano (10 puntos):** Topología 3D anatómica, normales unitarias, textura facial y deformación de expresiones dinámicas.
  - [ ] **Personaje principal (10 puntos):** Modelado del avatar principal con textura.
  - [ ] **Secuencia cinemática y animación (15 puntos):** Duración de 1.5 a 3 minutos, tomas dinámicas de cámara, fluidez temporal e integración de subtítulos.
  - [ ] **Mecánicas de juego, colisiones y control (15 puntos):** Jugabilidad 2D/3D, desplazamiento interactivo del avatar, colisiones precisas, controles fluidos y transiciones de estados/condiciones de juego.
  - [ ] **Estructuras de datos (15 puntos):** Implementación justificada de listas, pilas, colas, árboles y grafos.
  - [ ] **Gráficos, texturizado, iluminación y cámaras (20 puntos):** Conmutación perspectiva/ortográfica, doble buffer, iluminación compuesta, correcta aplicación de texturas en personajes y escenarios, dos fuentes de luz activas, materiales reactivos y Z-Buffer.
  - [ ] **Interfaz de usuario y menús (10 puntos):** Menú principal, pausa, barra de vida e indicadores en pantalla (HUD).
  - [ ] **Documentación (5 puntos):** Informe completo, diagramas técnicos y formato APA. La documentación debe ser clara, concisa y completa.
- **Evaluación Segunda PARTE (100 puntos = 15% de la calificación FINAL - PRESENTACIÓN INDIVIDUAL):**
  - [ ] Duración: 30 minutos.
  - [ ] Presentación oral clara comunicando de forma efectiva los aspectos más relevantes del proyecto.
  - [ ] Exposición y ejecución en vivo de la cinemática, las tomas de cámara dinámica y demostración del videojuego (gameplay con el personaje principal y el enfrentamiento con el villano).
  - [ ] Explicación de las decisiones de diseño, la narrativa, la composición cinematográfica y la temática del videojuego.
  - [ ] Explicación de los desafíos enfrentados durante el desarrollo.
  - [ ] Realizar modificaciones en tiempo real (Live Coding) a fin de validar el dominio técnico del proyecto.
- **Nota Bene:**
  - [ ] La cinemática debe reproducirse de manera fluida y sin errores críticos.
  - [ ] El juego debe funcionar correctamente, sin errores críticos.
  - [ ] El código incluye comentarios, es limpio, bien estructurado y fácil de entender.
  - [ ] Se debe demostrar el uso eficiente de las estructuras de datos y algoritmos utilizados.
  - [ ] Se debe cumplir con todos los requisitos establecidos.
  - [ ] *(Opcional)* Ampliar y personalizar el proyecto según sus intereses y conocimientos.

---

# Requerimientos del Documento

- [ ] **Portada institucional.**
- [ ] **Introducción:** Debe ser clara, concisa e incluir objetivos y alcance.
- [ ] **Requisitos:** Funcionales y no funcionales.
- [ ] **Diseño:** Arquitectura utilizada, diagrama general del sistema, topología del rostro, explicación de los algoritmos y diagramas de las estructuras de datos utilizados.
- [ ] **Implementación:** Explicación del código, librerías gráficas, algoritmos matemáticos utilizados, texturas y demás herramientas utilizadas.
- [ ] **Resultados:** Capturas de pantalla de la cinemática, iluminación, texturas y combate.
- [ ] **Manual de usuario:** Guía operativa de menús y mapeo de controles del juego. Incluir imágenes.
- [ ] **Conclusiones:** Logros técnicos, desafíos y limitaciones.
- [ ] **Referencias:** En formato APA.
- [ ] **Criterios de entrega y evaluación (5 puntos):**
  - [ ] La documentación debe ser clara, concisa y completa (informe completo, diagramas técnicos y formato APA).
  - [ ] Incluir el documento final en PDF y diagramas de la arquitectura en la carpeta `doc/` del repositorio.
  - [ ] Incluir el PDF en Google Drive nombrado como `DoctoFinalGC_Iniciales.pdf` dentro de `ProyectoFinalGC_Apellidos_Nombres/`.

# Idea del Proyecto: Escape the Maw

## Datos generales y arquitectura base
- [ ] **Título del proyecto:** `Escape the Maw`.
- [ ] **Selección definitiva del motor gráfico:** Evaluar `raylib` frente a `OpenGL/FreeGLUT` y definir la modalidad con la que se integrará el modelo facial 3D del villano ya existente en el repositorio.

## Contexto, personajes y narrativa
- [ ] **Personaje principal (Héroe/Avatar):** Modelar al arqueólogo con habilidades de defensa (visible en cinemáticas/mapa) y configurar la cámara en **primera persona** como los ojos del jugador al explorar y enfrentar los retos.
- [ ] **Antagonista (Jefe Final):** Integrar la cabeza devoradora de personas (modelo facial 3D de Fase 3) que acecha al jugador durante el recorrido y actúa como jefe final al salir del laberinto.
- [ ] **Flujo de progresión:** El jugador inicia visualizando el mapa del laberinto antes de adentrarse en él; debe resolver acertijos contra reloj para avanzar, escapar del laberinto y derrotar al jefe final.

## Ambientación y estética
- [ ] **Estilo visual:** Estética tipo película estadounidense ambientada en México, aplicando iluminación/filtro en tonos café y paleta terrosa.
- [ ] **Escenario:** Modelar un laberinto con paredes texturizadas tipo ladrillos cafés y atmósfera acorde a la narrativa.
- [ ] **Vista de mapa:** Permitir que en el primer nivel el jugador consulte el mapa del laberinto cuando lo desee (dejando vistas más limitadas para niveles posteriores).

## Mecánicas de juego y reglas
- [ ] **Acciones básicas del jugador (mínimo 3):**
  - [ ] Correr (desplazamiento fluido en primera persona).
  - [ ] Saltar.
  - [ ] Disparar (mecánica de defensa y ataque contra el jefe final).
- [ ] **Sistema de acertijos y tiempo:** Implementar acertijos/ejercicios dentro del laberinto con límite de tiempo; conforme avanza el reloj, la cabeza malvada se acerca cada vez más al jugador.
- [ ] **Condición de derrota (1 sola vida):** El jugador cuenta únicamente con **1 vida**; si se agota el tiempo resolviendo los acertijos o saliendo del laberinto, la cabeza alcanza y devora al personaje.
- [ ] **Condición de victoria:** Lograr salir del laberinto y enfrentar al jefe final, disparándole para reducir su barra de vida hasta derrotarlo.

## Cinemáticas específicas del proyecto
- [ ] **Cinemática de introducción / amenaza:** Mostrar el mapa del laberinto, la entrada del arqueólogo y a la cabeza malvada saltando, golpeando las paredes y gritando.
- [ ] **Cinemática de derrota (Game Over):** Simular que la cabeza se come/devora al personaje cuando se acaba el tiempo, además de rugir y hacer temblar el escenario al ganar el villano.
- [ ] **Cinemática de victoria:** Al vaciar la barra de vida del jefe final, animar que la cabeza grite, explote y se desintegre.

## Alcances y limitaciones
- [ ] **Alcances (Entrega funcional):**
  - [ ] 1 nivel de laberinto completo y jugable con acceso libre al mapa.
  - [ ] Acertijos funcionales integrados en el recorrido (estructurados mediante árboles de decisión).
  - [ ] Enfrentamiento final funcional contra la cabeza 3D con barra de vida y disparos.
  - [ ] Cinemáticas implementadas (introducción/golpes en paredes, derrota/devorar y victoria/explosión).
- [ ] **Limitaciones (Control de alcance):**
  - [ ] Mantener los acertijos con una complejidad sencilla para asegurar su funcionamiento dentro del tiempo de desarrollo.
  - [ ] Limitar la entrega inicial a 1 nivel jugable + jefe final (dejando los 3 niveles planeados y las vistas restringidas del mapa como expansión futura si alcanza el tiempo).
  - [ ] Implementar un combate final sencillo y funcional, con posibilidad de hacerlo más elaborado si sobra tiempo antes de la entrega.
