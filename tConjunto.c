#include "tConjunto.h"

void crearConjuntoVacio(tConjunto* s) {
    crearListaVacia(&s->elementos);
}

int esConjuntoVacio(tConjunto s) {
    return esListaVacia(s.elementos);
}

void insertarConjunto(tConjunto* s, tElemento e) {
    if (!perteneceLista(s->elementos, e)) {
        insertarFinalLista(&s->elementos, e);
    }
}

int perteneceConjunto(tConjunto s, tElemento e) {
    return perteneceLista(s.elementos, e);
}

int cardinalConjunto(tConjunto s) {
    return longitudLista(s.elementos);
}

void liberarConjunto(tConjunto* s) {
    liberarLista(&s->elementos);
}
