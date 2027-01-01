# Caos espacial
 
Proyecto final de **Simulación Física para Videojuegos**.
 
Un cañón dispara un proyectil con el impulso y la masa que elige el jugador. La gravedad de los planetas curva la trayectoria, y hay que acertar a un objetivo sujeto a un muelle. Tres niveles con planetas, asteroides y una nebulosa que frena el proyectil.
 
## Cómo ejecutarlo
 
1. Abre la solución (`.sln`) con Visual Studio.
2. Compila en x64 (Debug).
3. Ejecuta. El juego empieza en el nivel 1.
 
## Cómo se juega
 
Apuntas con el ratón, ajustas el impulso y la masa y disparas. La línea de puntos muestra el principio de la trayectoria, curvada por la gravedad de los planetas cercanos; el resto tienes que adivinarlo. Al acertar en el objetivo, explota y pasas al siguiente nivel. Tras el nivel 3 se vuelve al 1.
 
## Controles
 
| Control | Acción |
| --- | --- |
| Mover el ratón | Apuntar: el cañón gira por la culata hacia el puntero |
| J / L | Ajuste: girar el cañón 5° a la izquierda / derecha (no se puede usar debido al actual movimiento con el ratón) |
| I / K | Más / menos impulso (×1,2; de 4 a 25) |
| M / N | Más / menos masa del proyectil (×1,2; de 1 a 2.000) |
| Espacio | Disparar (como mucho una bala cada 0,8 s) |
| R | Reiniciar el nivel actual |
 
Arriba a la izquierda se ven el nivel, el ángulo del cañón, el impulso, la masa y los disparos hechos en el nivel.
 
## Niveles
 
1. **Un planeta** entre el cañón y el objetivo, que está sobre un resorte.
2. **Dos planetas y cinco asteroides** de distinta forma y masa que se interponen en el camino.
3. **Dos planetas y una nebulosa** que frena el proyectil al atravesarla. El objetivo cuelga de un muelle.
 
## Truco
 
Si disparas contra un planeta con la masa muy alta…
 
## Requisitos del enunciado
 
La memoria explica cada uno con sus ecuaciones y valores. Resumen:
 
- **Generadores de partículas**: explosión al acertar (distribución uniforme, partículas de distinta masa) y nebulosa (distribución gaussiana).
- **Sólidos rígidos** de distinta forma, tamaño, masa y tensor de inercia: proyectil, objetivo y asteroides (esfera, caja y cápsula).
- **Cuaternión calculado a mano**: orientación del cañón.
- **Generadores de fuerza**: gravedad de los planetas y rozamiento de la nebulosa.
- **Muelles**: resorte (niveles 1 y 2) y muelle colgado (nivel 3).
- **Destrucción** de partículas y sólidos al salir de la escena o acabar su vida.
- **Interacción** con teclado y ratón.