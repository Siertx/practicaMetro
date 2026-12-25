#include "tLista.h"

#include <stdio.h>
#include <stdlib.h>

void crearListaVacia(tLista* l) {
    l->inicio = NULL;
    l->fin = NULL;
    l->longitud = 0;
}

int esListaVacia(tLista l) {
    return l.inicio == NULL;
}

void insertarInicioLista(tLista* l, tElemento e) {
    tNodoLista* nuevo = (tNodoLista*)malloc(sizeof(tNodoLista));
    if (nuevo == NULL) {
        fprintf(stderr, "Error: memoria insuficiente al insertar en lista.\n");
        exit(EXIT_FAILURE);
    }
    asignarElemento(&nuevo->info, e);
    nuevo->sig = l->inicio;
    l->inicio = nuevo;
    if (l->fin == NULL) {
        l->fin = nuevo;
    }
    l->longitud++;
}

void insertarFinalLista(tLista* l, tElemento e) {
    tNodoLista* nuevo = (tNodoLista*)malloc(sizeof(tNodoLista));
    if (nuevo == NULL) {
        fprintf(stderr, "Error: memoria insuficiente al insertar en lista.\n");
        exit(EXIT_FAILURE);
    }
    asignarElemento(&nuevo->info, e);
    nuevo->sig = NULL;
    if (l->fin == NULL) {
        l->inicio = nuevo;
        l->fin = nuevo;
    } else {
        l->fin->sig = nuevo;
        l->fin = nuevo;
    }
    l->longitud++;
}

void eliminarPrimeroLista(tLista* l) {
    if (esListaVacia(*l)) {
        return;
    }
    tNodoLista* aux = l->inicio;
    l->inicio = aux->sig;
    if (l->inicio == NULL) {
        l->fin = NULL;
    }
    free(aux);
    l->longitud--;
}

tElemento obtenerPrimeroLista(tLista l) {
    if (esListaVacia(l)) {
        return crearElemento("");
    }
    return l.inicio->info;
}

int perteneceLista(tLista l, tElemento e) {
    tNodoLista* aux = l.inicio;
    while (aux != NULL) {
        if (igualElemento(aux->info, e)) {
            return 1;
        }
        aux = aux->sig;
    }
    return 0;
}

int longitudLista(tLista l) {
    return l.longitud;
}

void copiarLista(tLista origen, tLista* destino) {
    crearListaVacia(destino);
    tNodoLista* aux = origen.inicio;
    while (aux != NULL) {
        insertarFinalLista(destino, aux->info);
        aux = aux->sig;
    }
}

void mostrarLista(tLista l) {
    tNodoLista* aux = l.inicio;
    while (aux != NULL) {
        printf("  - ");
        mostrarElemento(aux->info);
        printf("\n");
        aux = aux->sig;
    }
}

void liberarLista(tLista* l) {
    tNodoLista* aux = l->inicio;
    while (aux != NULL) {
        tNodoLista* sig = aux->sig;
        free(aux);
        aux = sig;
    }
    l->inicio = NULL;
    l->fin = NULL;
    l->longitud = 0;
}

void iniciarIteradorLista(tLista l, tIteradorLista* it) {
    it->actual = l.inicio;
}

int haySiguienteLista(tIteradorLista it) {
    return it.actual != NULL;
}

tElemento siguienteLista(tIteradorLista* it) {
    tElemento e = it->actual->info;
    it->actual = it->actual->sig;
    return e;
}
