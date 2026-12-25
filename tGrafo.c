#include "tGrafo.h"

#include "tCola.h"
#include "tConjunto.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Estructura interna auxiliar para reconstruir caminos en BFS */
typedef struct NodoPadre {
    tElemento vertice;
    tElemento padre;
    int tienePadre;
    struct NodoPadre* sig;
} tNodoPadre;

static void agregarPadre(tNodoPadre** tabla, tElemento vertice, tElemento padre, int tienePadre) {
    tNodoPadre* nuevo = (tNodoPadre*)malloc(sizeof(tNodoPadre));
    if (nuevo == NULL) {
        fprintf(stderr, "Error: memoria insuficiente al registrar predecesor.\n");
        exit(EXIT_FAILURE);
    }
    asignarElemento(&nuevo->vertice, vertice);
    asignarElemento(&nuevo->padre, padre);
    nuevo->tienePadre = tienePadre;
    nuevo->sig = *tabla;
    *tabla = nuevo;
}

static int obtenerPadre(tNodoPadre* tabla, tElemento vertice, tElemento* padre) {
    tNodoPadre* aux = tabla;
    while (aux != NULL) {
        if (igualElemento(aux->vertice, vertice)) {
            if (!aux->tienePadre) {
                return 0;
            }
            asignarElemento(padre, aux->padre);
            return 1;
        }
        aux = aux->sig;
    }
    return 0;
}

static void liberarTablaPadres(tNodoPadre** tabla) {
    tNodoPadre* aux = *tabla;
    while (aux != NULL) {
        tNodoPadre* sig = aux->sig;
        free(aux);
        aux = sig;
    }
    *tabla = NULL;
}

static tNodoOrigen* buscarNodoOrigen(tGrafo g, tElemento origen) {
    tNodoOrigen* aux = g.inicio;
    while (aux != NULL) {
        if (igualElemento(aux->origen, origen)) {
            return aux;
        }
        aux = aux->sig;
    }
    return NULL;
}

void crearGrafoVacio(tGrafo* g) {
    g->inicio = NULL;
    g->fin = NULL;
    g->numVertices = 0;
}

void insertarOrigen(tGrafo* g, tElemento origen) {
    tNodoOrigen* existente = buscarNodoOrigen(*g, origen);
    if (existente != NULL) {
        /* Si el vértice ya existe, fusionamos sus líneas sin duplicar el nodo */
        fusionarLineas(&existente->origen, origen);
        return;
    }

    tNodoOrigen* nuevo = (tNodoOrigen*)malloc(sizeof(tNodoOrigen));
    if (nuevo == NULL) {
        fprintf(stderr, "Error: memoria insuficiente al insertar vértice.\n");
        exit(EXIT_FAILURE);
    }
    asignarElemento(&nuevo->origen, origen);
    crearListaVacia(&nuevo->adyacentes);
    nuevo->sig = NULL;

    if (g->fin == NULL) {
        g->inicio = nuevo;
        g->fin = nuevo;
    } else {
        g->fin->sig = nuevo;
        g->fin = nuevo;
    }
    g->numVertices++;
}

void insertarDestino(tGrafo* g, tElemento origen, tElemento destino) {
    tNodoOrigen* nodoOrigen = buscarNodoOrigen(*g, origen);
    if (nodoOrigen == NULL) {
        return;
    }
    if (!perteneceLista(nodoOrigen->adyacentes, destino)) {
        insertarFinalLista(&nodoOrigen->adyacentes, destino);
    }
}

int esGrafoVacio(tGrafo g) {
    return g.inicio == NULL;
}

int perteneceAOrigenes(tGrafo g, tElemento origen) {
    return buscarNodoOrigen(g, origen) != NULL;
}

int perteneceADestinos(tGrafo g, tElemento origen, tElemento destino) {
    tNodoOrigen* nodoOrigen = buscarNodoOrigen(g, origen);
    if (nodoOrigen == NULL) {
        return 0;
    }
    return perteneceLista(nodoOrigen->adyacentes, destino);
}

void listaAdyacencia(tGrafo g, tElemento origen, tLista* adyacentes) {
    crearListaVacia(adyacentes);
    tNodoOrigen* nodoOrigen = buscarNodoOrigen(g, origen);
    if (nodoOrigen == NULL) {
        return;
    }

    /* Devolvemos la información actualizada de cada vértice adyacente */
    tIteradorLista it;
    iniciarIteradorLista(nodoOrigen->adyacentes, &it);
    while (haySiguienteLista(it)) {
        tElemento vecino = siguienteLista(&it);
        tElemento actualizado;
        if (obtenerVertice(g, vecino, &actualizado)) {
            insertarFinalLista(adyacentes, actualizado);
        } else {
            insertarFinalLista(adyacentes, vecino);
        }
    }
}

void recorridoAnchura(tGrafo g, tElemento origen, tLista* recorrido) {
    crearListaVacia(recorrido);
    tElemento inicial;
    if (!obtenerVertice(g, origen, &inicial)) {
        return;
    }

    tCola cola;
    tConjunto visitados;
    crearColaVacia(&cola);
    crearConjuntoVacio(&visitados);

    encolar(&cola, inicial);
    insertarConjunto(&visitados, inicial);

    while (!esColaVacia(cola)) {
        tElemento actual = primeroCola(cola);
        desencolar(&cola);
        insertarFinalLista(recorrido, actual);

        tLista adyacentes;
        listaAdyacencia(g, actual, &adyacentes);

        tIteradorLista it;
        iniciarIteradorLista(adyacentes, &it);
        while (haySiguienteLista(it)) {
            tElemento vecino = siguienteLista(&it);
            if (!perteneceConjunto(visitados, vecino)) {
                insertarConjunto(&visitados, vecino);
                encolar(&cola, vecino);
            }
        }
        liberarLista(&adyacentes);
    }

    liberarCola(&cola);
    liberarConjunto(&visitados);
}

int buscarCamino(tGrafo g, tElemento origen, tElemento destino, tLista* camino) {
    crearListaVacia(camino);
    tElemento inicial;
    tElemento meta;
    if (!obtenerVertice(g, origen, &inicial) || !obtenerVertice(g, destino, &meta)) {
        return 0;
    }

    if (igualElemento(inicial, meta)) {
        insertarFinalLista(camino, inicial);
        return 1;
    }

    tCola cola;
    tConjunto visitados;
    tNodoPadre* padres = NULL;
    int encontrado = 0;

    crearColaVacia(&cola);
    crearConjuntoVacio(&visitados);

    encolar(&cola, inicial);
    insertarConjunto(&visitados, inicial);
    agregarPadre(&padres, inicial, inicial, 0);

    while (!esColaVacia(cola) && !encontrado) {
        tElemento actual = primeroCola(cola);
        desencolar(&cola);

        tLista adyacentes;
        listaAdyacencia(g, actual, &adyacentes);

        tIteradorLista it;
        iniciarIteradorLista(adyacentes, &it);
        while (haySiguienteLista(it)) {
            tElemento vecino = siguienteLista(&it);
            if (!perteneceConjunto(visitados, vecino)) {
                insertarConjunto(&visitados, vecino);
                agregarPadre(&padres, vecino, actual, 1);
                if (igualElemento(vecino, meta)) {
                    encontrado = 1;
                    break;
                }
                encolar(&cola, vecino);
            }
        }
        liberarLista(&adyacentes);
    }

    if (encontrado) {
        tElemento cursor = meta;
        tElemento padre;
        insertarInicioLista(camino, cursor);
        while (obtenerPadre(padres, cursor, &padre)) {
            insertarInicioLista(camino, padre);
            cursor = padre;
        }
    }

    liberarTablaPadres(&padres);
    liberarCola(&cola);
    liberarConjunto(&visitados);
    return encontrado;
}

int obtenerVertice(tGrafo g, tElemento buscado, tElemento* resultado) {
    tNodoOrigen* nodo = buscarNodoOrigen(g, buscado);
    if (nodo == NULL) {
        return 0;
    }
    if (resultado != NULL) {
        asignarElemento(resultado, nodo->origen);
    }
    return 1;
}

int buscarVerticePorNombre(tGrafo g, const char* nombre, tElemento* resultado) {
    if (nombre == NULL || nombre[0] == '\0') {
        return 0;
    }

    /* Primera pasada: coincidencia exacta */
    tNodoOrigen* aux = g.inicio;
    while (aux != NULL) {
        if (strcmp(obtenerNombre(&aux->origen), nombre) == 0) {
            if (resultado != NULL) {
                asignarElemento(resultado, aux->origen);
            }
            return 1;
        }
        aux = aux->sig;
    }

    /* Segunda pasada: coincidencia sin tildes ni distinción de mayúsculas */
    aux = g.inicio;
    while (aux != NULL) {
        if (igualNombreNormalizado(obtenerNombre(&aux->origen), nombre)) {
            if (resultado != NULL) {
                asignarElemento(resultado, aux->origen);
            }
            return 1;
        }
        aux = aux->sig;
    }

    return 0;
}

int numeroVertices(tGrafo g) {
    return g.numVertices;
}

int numeroAristas(tGrafo g) {
    int total = 0;
    tNodoOrigen* aux = g.inicio;
    while (aux != NULL) {
        total += longitudLista(aux->adyacentes);
        aux = aux->sig;
    }
    return total;
}

void liberarGrafo(tGrafo* g) {
    tNodoOrigen* aux = g->inicio;
    while (aux != NULL) {
        tNodoOrigen* sig = aux->sig;
        liberarLista(&aux->adyacentes);
        free(aux);
        aux = sig;
    }
    g->inicio = NULL;
    g->fin = NULL;
    g->numVertices = 0;
}
