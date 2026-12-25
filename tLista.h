#ifndef PRACTICAMETRO_TLISTA_H
#define PRACTICAMETRO_TLISTA_H

#include "tElemento.h"

typedef struct NodoLista {
    tElemento info;
    struct NodoLista* sig;
} tNodoLista;

typedef struct {
    tNodoLista* inicio;
    tNodoLista* fin;
    int longitud;
} tLista;

/* Iterador para recorrer la lista externamente respetando el encapsulamiento */
typedef struct {
    const tNodoLista* actual;
} tIteradorLista;

void crearListaVacia(tLista* l);
int esListaVacia(tLista l);
void insertarInicioLista(tLista* l, tElemento e);
void insertarFinalLista(tLista* l, tElemento e);
void eliminarPrimeroLista(tLista* l);
tElemento obtenerPrimeroLista(tLista l);
int perteneceLista(tLista l, tElemento e);
int longitudLista(tLista l);
void copiarLista(tLista origen, tLista* destino);
void mostrarLista(tLista l);
void liberarLista(tLista* l);

/* Operaciones de iteración */
void iniciarIteradorLista(tLista l, tIteradorLista* it);
int haySiguienteLista(tIteradorLista it);
tElemento siguienteLista(tIteradorLista* it);

#endif /* PRACTICAMETRO_TLISTA_H */
