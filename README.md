# Práctica Grafos — Metro de Madrid (Estructuras de Datos)

Proyecto en C que implementa el **TAD Grafo** mediante **listas de adyacencia dinámicas** y lo utiliza para modelar la red del Metro de Madrid a partir de los 12 ficheros de texto (`L1.txt` – `L12.txt`).

## Justificación de la representación

Según el enunciado, el grafo a modelar es **disperso, conexo y no dirigido**:

- Cada estación solo se conecta con unas pocas estaciones adyacentes (habitualmente entre 1 y 6), por lo que el número de aristas $E$ es mucho menor que $V^2$.
- Una **lista de adyacencia dinámica** requiere espacio $O(V + E)$ en lugar de $O(V^2)$ de una matriz de adyacencia, no impone un límite fijo al número de vértices y permite recorrer las estaciones adyacentes de forma eficiente en tiempo proporcional a su grado.
- Al ser no dirigido, cada conexión entre dos estaciones consecutivas `A` y `B` se añade en ambos sentidos (`insertarDestino(g, A, B)` e `insertarDestino(g, B, A)`).

## Estructura del proyecto

| Archivo | Descripción |
| :--- | :--- |
| `tElemento.h` / `tElemento.c` | TAD Elemento: representa una estación (nombre y líneas a las que pertenece). Incluye comparación exacta y comparación normalizada sin tildes ni distinción de mayúsculas. |
| `tLista.h` / `tLista.c` | TAD Lista dinámica con punteros a inicio y fin e iterador para recorrerla sin romper el encapsulamiento. |
| `tCola.h` / `tCola.c` | TAD Cola (FIFO) dinámica utilizada en el recorrido en anchura y cálculo de caminos. |
| `tConjunto.h` / `tConjunto.c` | TAD Conjunto dinámico (apoyado exclusivamente en la interfaz de `tLista`) para controlar los vértices visitados. |
| `tGrafo.h` / `tGrafo.c` | TAD Grafo mediante listas de adyacencia. Incluye la interfaz básica, recorrido en anchura (BFS) y búsqueda de camino entre dos vértices. |
| `main.c` | Carga `L1.txt`–`L12.txt` usando exclusivamente la interfaz de `tGrafo` y ofrece un menú interactivo. |
| `datos/` | Ficheros oficiales UTF-8 `L1.txt` a `L12.txt` con las estaciones de cada línea. |

## Interfaz básica del TAD Grafo

```c
void crearGrafoVacio(tGrafo* g);
void insertarOrigen(tGrafo* g, tElemento origen);
void insertarDestino(tGrafo* g, tElemento origen, tElemento destino);
int esGrafoVacio(tGrafo g);
int perteneceAOrigenes(tGrafo g, tElemento origen);
int perteneceADestinos(tGrafo g, tElemento origen, tElemento destino);
void listaAdyacencia(tGrafo g, tElemento origen, tLista* adyacentes);
```

Además, `tGrafo` implementa:

- `recorridoAnchura(tGrafo g, tElemento origen, tLista* recorrido)` (BFS con `tCola` y `tConjunto`).
- `buscarCamino(tGrafo g, tElemento origen, tElemento destino, tLista* camino)` (BFS con reconstrucción de camino mínimo en número de paradas).
- `obtenerVertice`, `buscarVerticePorNombre`, `numeroVertices`, `numeroAristas` y `liberarGrafo`.

## Funcionalidades del programa

1. **Construcción del grafo:** lee `L1.txt`–`L12.txt` (en `datos/`, `.` o `../datos/`) y añade estaciones y conexiones usando solo la interfaz de `tGrafo`. Las líneas circulares (6 y 12) se procesan de forma lineal tal y como vienen en los archivos, según indica el enunciado.
2. **Consultar estaciones:** indica si la estación existe, las líneas a las que pertenece y sus estaciones adyacentes.
3. **Recorrido en anchura (BFS):** recorre la red desde una estación origen mostrando el orden de visita.
4. **Camino entre dos estaciones:** calcula e imprime un camino entre origen y destino indicando las líneas y posibles transbordos.
5. **Resumen de la red:** muestra el número total de estaciones únicas y conexiones cargadas.

## Compilación y ejecución

### Desde CLion
Abre la carpeta `practicaMetro` en CLion, deja que CMake cargue `CMakeLists.txt` y pulsa **Run**. Los ficheros de `datos/` se copian automáticamente al directorio de compilación.

### Desde terminal (CMake / GCC)
```bash
cmake -S . -B build
cmake --build build
./build/practicaMetro
```
O directamente con GCC:
```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c tElemento.c tLista.c tCola.c tConjunto.c tGrafo.c -o practicaMetro
./practicaMetro
```
