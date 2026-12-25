#ifndef PRACTICAMETRO_TGRAFO_H
#define PRACTICAMETRO_TGRAFO_H

#include "tElemento.h"
#include "tLista.h"

/*
 * Implementación del TAD Grafo mediante listas de adyacencia dinámicas.
 * Adecuada para grafos dispersos (como el Metro de Madrid), ya que ocupa
 * O(V + E) en memoria frente a O(V^2) de una matriz de adyacencia y no
 * requiere conocer de antemano el número total de vértices.
 */
typedef struct NodoOrigen {
    tElemento origen;
    tLista adyacentes;
    struct NodoOrigen* sig;
} tNodoOrigen;

typedef struct {
    tNodoOrigen* inicio;
    tNodoOrigen* fin;
    int numVertices;
} tGrafo;

/* Interfaz básica del TAD Grafo */
void crearGrafoVacio(tGrafo* g);
void insertarOrigen(tGrafo* g, tElemento origen);
void insertarDestino(tGrafo* g, tElemento origen, tElemento destino);
int esGrafoVacio(tGrafo g);
int perteneceAOrigenes(tGrafo g, tElemento origen);
int perteneceADestinos(tGrafo g, tElemento origen, tElemento destino);
void listaAdyacencia(tGrafo g, tElemento origen, tLista* adyacentes);

/* Operaciones de recorrido y cálculo de caminos (usan tCola y tConjunto) */
void recorridoAnchura(tGrafo g, tElemento origen, tLista* recorrido);
int buscarCamino(tGrafo g, tElemento origen, tElemento destino, tLista* camino);

/* Consultas auxiliares y liberación de memoria */
int obtenerVertice(tGrafo g, tElemento buscado, tElemento* resultado);
int buscarVerticePorNombre(tGrafo g, const char* nombre, tElemento* resultado);
int numeroVertices(tGrafo g);
int numeroAristas(tGrafo g);
void liberarGrafo(tGrafo* g);

#endif /* PRACTICAMETRO_TGRAFO_H */
