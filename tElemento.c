#include "tElemento.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static void copiarCadenaSegura(char* destino, const char* origen, size_t maxLen) {
    if (maxLen == 0) {
        return;
    }
    if (origen == NULL) {
        destino[0] = '\0';
        return;
    }
    size_t len = strlen(origen);
    if (len >= maxLen) {
        len = maxLen - 1;
    }
    memcpy(destino, origen, len);
    destino[len] = '\0';
}

/* Normaliza una cadena UTF-8 a ASCII minúscula sin tildes ni espacios redundantes */
static void normalizarNombre(const char* src, char* dst, size_t maxLen) {
    size_t i = 0;
    size_t j = 0;
    int espacioPendiente = 0;

    while (src[i] != '\0' && isspace((unsigned char)src[i])) {
        i++;
    }

    while (src[i] != '\0' && j + 1 < maxLen) {
        unsigned char c = (unsigned char)src[i];

        if (isspace(c)) {
            espacioPendiente = 1;
            i++;
            continue;
        }

        if (espacioPendiente && j > 0 && j + 1 < maxLen) {
            dst[j++] = ' ';
            espacioPendiente = 0;
        }

        if (c == 0xC3 && src[i + 1] != '\0') {
            unsigned char s = (unsigned char)src[i + 1];
            char norm = '\0';
            switch (s) {
                case 0x80: case 0x81: case 0x82: case 0x83: case 0x84: case 0x85:
                case 0xA0: case 0xA1: case 0xA2: case 0xA3: case 0xA4: case 0xA5:
                    norm = 'a';
                    break;
                case 0x88: case 0x89: case 0x8A: case 0x8B:
                case 0xA8: case 0xA9: case 0xAA: case 0xAB:
                    norm = 'e';
                    break;
                case 0x8C: case 0x8D: case 0x8E: case 0x8F:
                case 0xAC: case 0xAD: case 0xAE: case 0xAF:
                    norm = 'i';
                    break;
                case 0x92: case 0x93: case 0x94: case 0x95: case 0x96:
                case 0xB2: case 0xB3: case 0xB4: case 0xB5: case 0xB6:
                    norm = 'o';
                    break;
                case 0x99: case 0x9A: case 0x9B: case 0x9C:
                case 0xB9: case 0xBA: case 0xBB: case 0xBC:
                    norm = 'u';
                    break;
                case 0x91: case 0xB1:
                    norm = 'n';
                    break;
                case 0x87: case 0xA7:
                    norm = 'c';
                    break;
                default:
                    norm = '\0';
                    break;
            }
            if (norm != '\0') {
                dst[j++] = norm;
                i += 2;
                continue;
            }
        }

        dst[j++] = (char)tolower(c);
        i++;
    }

    dst[j] = '\0';
}

tElemento crearElemento(const char* nombre) {
    tElemento e;
    copiarCadenaSegura(e.nombre, nombre, MAX_NOMBRE);
    e.numLineas = 0;
    return e;
}

tElemento crearElementoConLinea(const char* nombre, int linea) {
    tElemento e = crearElemento(nombre);
    agregarLinea(&e, linea);
    return e;
}

void asignarElemento(tElemento* destino, tElemento origen) {
    *destino = origen;
}

int igualElemento(tElemento a, tElemento b) {
    return strcmp(a.nombre, b.nombre) == 0;
}

int igualNombreNormalizado(const char* a, const char* b) {
    char na[MAX_NOMBRE];
    char nb[MAX_NOMBRE];
    if (a == NULL || b == NULL) {
        return 0;
    }
    normalizarNombre(a, na, MAX_NOMBRE);
    normalizarNombre(b, nb, MAX_NOMBRE);
    return strcmp(na, nb) == 0;
}

void agregarLinea(tElemento* e, int linea) {
    if (e == NULL || linea <= 0 || e->numLineas >= MAX_LINEAS) {
        return;
    }
    if (perteneceALinea(*e, linea)) {
        return;
    }
    /* Insertar manteniendo el array de líneas ordenado */
    int pos = e->numLineas;
    while (pos > 0 && e->lineas[pos - 1] > linea) {
        e->lineas[pos] = e->lineas[pos - 1];
        pos--;
    }
    e->lineas[pos] = linea;
    e->numLineas++;
}

void fusionarLineas(tElemento* destino, tElemento origen) {
    for (int i = 0; i < origen.numLineas; i++) {
        agregarLinea(destino, origen.lineas[i]);
    }
}

int perteneceALinea(tElemento e, int linea) {
    for (int i = 0; i < e.numLineas; i++) {
        if (e.lineas[i] == linea) {
            return 1;
        }
    }
    return 0;
}

int lineaComun(tElemento a, tElemento b) {
    for (int i = 0; i < a.numLineas; i++) {
        if (perteneceALinea(b, a.lineas[i])) {
            return a.lineas[i];
        }
    }
    return 0;
}

const char* obtenerNombre(const tElemento* e) {
    if (e == NULL) {
        return "";
    }
    return e->nombre;
}

int obtenerNumLineas(tElemento e) {
    return e.numLineas;
}

int obtenerLinea(tElemento e, int indice) {
    if (indice < 0 || indice >= e.numLineas) {
        return -1;
    }
    return e.lineas[indice];
}

void mostrarLineas(tElemento e) {
    if (e.numLineas == 0) {
        printf("sin líneas");
        return;
    }
    for (int i = 0; i < e.numLineas; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("L%d", e.lineas[i]);
    }
}

void mostrarElemento(tElemento e) {
    printf("%s (", e.nombre);
    mostrarLineas(e);
    printf(")");
}
