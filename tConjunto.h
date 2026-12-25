#ifndef PRACTICAMETRO_TCONJUNTO_H
#define PRACTICAMETRO_TCONJUNTO_H

#include "tElemento.h"
#include "tLista.h"

/* Conjunto dinámico implementado exclusivamente mediante la interfaz de tLista */
typedef struct {
    tLista elementos;
} tConjunto;

void crearConjuntoVacio(tConjunto* s);
int esConjuntoVacio(tConjunto s);
void insertarConjunto(tConjunto* s, tElemento e);
int perteneceConjunto(tConjunto s, tElemento e);
int cardinalConjunto(tConjunto s);
void liberarConjunto(tConjunto* s);

#endif /* PRACTICAMETRO_TCONJUNTO_H */
