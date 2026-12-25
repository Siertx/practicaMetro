#include "tCola.h"

#include <stdio.h>
#include <stdlib.h>

void crearColaVacia(tCola* c) {
    c->frente = NULL;
    c->final = NULL;
}

int esColaVacia(tCola c) {
    return c.frente == NULL;
}

void encolar(tCola* c, tElemento e) {
    tNodoCola* nuevo = (tNodoCola*)malloc(sizeof(tNodoCola));
    if (nuevo == NULL) {
        fprintf(stderr, "Error: memoria insuficiente al encolar.\n");
        exit(EXIT_FAILURE);
    }
    asignarElemento(&nuevo->info, e);
    nuevo->sig = NULL;
    if (c->final == NULL) {
        c->frente = nuevo;
        c->final = nuevo;
    } else {
        c->final->sig = nuevo;
        c->final = nuevo;
    }
}

void desencolar(tCola* c) {
    if (esColaVacia(*c)) {
        return;
    }
    tNodoCola* aux = c->frente;
    c->frente = aux->sig;
    if (c->frente == NULL) {
        c->final = NULL;
    }
    free(aux);
}

tElemento primeroCola(tCola c) {
    if (esColaVacia(c)) {
        return crearElemento("");
    }
    return c.frente->info;
}

void liberarCola(tCola* c) {
    tNodoCola* aux = c->frente;
    while (aux != NULL) {
        tNodoCola* sig = aux->sig;
        free(aux);
        aux = sig;
    }
    c->frente = NULL;
    c->final = NULL;
}
