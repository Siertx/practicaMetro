#ifndef PRACTICAMETRO_TCOLA_H
#define PRACTICAMETRO_TCOLA_H

#include "tElemento.h"

typedef struct NodoCola {
    tElemento info;
    struct NodoCola* sig;
} tNodoCola;

typedef struct {
    tNodoCola* frente;
    tNodoCola* final;
} tCola;

void crearColaVacia(tCola* c);
int esColaVacia(tCola c);
void encolar(tCola* c, tElemento e);
void desencolar(tCola* c);
tElemento primeroCola(tCola c);
void liberarCola(tCola* c);

#endif /* PRACTICAMETRO_TCOLA_H */
