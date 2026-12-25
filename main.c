#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "tElemento.h"
#include "tGrafo.h"
#include "tLista.h"

#define NUM_LINEAS_METRO 12
#define TAM_BUFFER 256

static void leerLineaEntrada(char* buffer, size_t tam) {
    if (fgets(buffer, (int)tam, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    size_t len = strlen(buffer);
    while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r')) {
        buffer[--len] = '\0';
    }
}

static void limpiarLineaFichero(char* linea) {
    /* Quitar posible BOM UTF-8 al principio de la primera línea */
    if ((unsigned char)linea[0] == 0xEF &&
        (unsigned char)linea[1] == 0xBB &&
        (unsigned char)linea[2] == 0xBF) {
        memmove(linea, linea + 3, strlen(linea + 3) + 1);
    }

    size_t inicio = 0;
    while (linea[inicio] != '\0' && isspace((unsigned char)linea[inicio])) {
        inicio++;
    }
    if (inicio > 0) {
        memmove(linea, linea + inicio, strlen(linea + inicio) + 1);
    }

    size_t len = strlen(linea);
    while (len > 0 && isspace((unsigned char)linea[len - 1])) {
        linea[--len] = '\0';
    }
}

static FILE* abrirFicheroLinea(int numLinea, char* rutaUsada, size_t tamRuta) {
    const char* plantillas[] = {
        "datos/L%d.txt",
        "L%d.txt",
        "../datos/L%d.txt",
        "datos/L%02d.txt",
        "L%02d.txt",
        "../datos/L%02d.txt"
    };
    const size_t numPlantillas = sizeof(plantillas) / sizeof(plantillas[0]);

    for (size_t i = 0; i < numPlantillas; i++) {
        snprintf(rutaUsada, tamRuta, plantillas[i], numLinea);
        FILE* f = fopen(rutaUsada, "r");
        if (f != NULL) {
            return f;
        }
    }
    return NULL;
}

/*
 * Construye el grafo del Metro de Madrid usando EXCLUSIVAMENTE la interfaz
 * del TAD Grafo (crearGrafoVacio, insertarOrigen, insertarDestino).
 */
static int cargarMetro(tGrafo* metro, int* lineasCargadas, int* lecturasTotales) {
    crearGrafoVacio(metro);
    *lineasCargadas = 0;
    *lecturasTotales = 0;

    for (int numLinea = 1; numLinea <= NUM_LINEAS_METRO; numLinea++) {
        char ruta[TAM_BUFFER];
        FILE* f = abrirFicheroLinea(numLinea, ruta, sizeof(ruta));
        if (f == NULL) {
            fprintf(stderr, "Aviso: no se pudo abrir el fichero de la línea %d.\n", numLinea);
            continue;
        }

        char buffer[TAM_BUFFER];
        int hayAnterior = 0;
        tElemento anterior;

        while (fgets(buffer, sizeof(buffer), f) != NULL) {
            limpiarLineaFichero(buffer);
            if (buffer[0] == '\0') {
                continue;
            }

            tElemento actual = crearElementoConLinea(buffer, numLinea);
            insertarOrigen(metro, actual);
            (*lecturasTotales)++;

            if (hayAnterior) {
                /* Grafo no dirigido: arista en ambos sentidos */
                insertarDestino(metro, anterior, actual);
                insertarDestino(metro, actual, anterior);
            }

            asignarElemento(&anterior, actual);
            hayAnterior = 1;
        }

        fclose(f);
        (*lineasCargadas)++;
    }

    return *lineasCargadas > 0;
}

static void consultarEstacion(tGrafo metro) {
    char nombre[TAM_BUFFER];
    printf("\nIntroduce el nombre de la estación: ");
    leerLineaEntrada(nombre, sizeof(nombre));

    tElemento estacion;
    if (!buscarVerticePorNombre(metro, nombre, &estacion)) {
        printf("La estación \"%s\" NO existe en el grafo.\n", nombre);
        return;
    }

    printf("\nEstación encontrada: %s\n", obtenerNombre(&estacion));
    printf("Líneas a las que pertenece: ");
    mostrarLineas(estacion);
    printf("\n");

    tLista adyacentes;
    listaAdyacencia(metro, estacion, &adyacentes);
    printf("Estaciones adyacentes (%d):\n", longitudLista(adyacentes));
    mostrarLista(adyacentes);
    liberarLista(&adyacentes);
}

static void mostrarRecorridoAnchura(tGrafo metro) {
    char nombre[TAM_BUFFER];
    char opcionStr[TAM_BUFFER];

    printf("\nIntroduce la estación de origen para el recorrido en anchura (BFS): ");
    leerLineaEntrada(nombre, sizeof(nombre));

    tElemento origen;
    if (!buscarVerticePorNombre(metro, nombre, &origen)) {
        printf("La estación \"%s\" NO existe en el grafo.\n", nombre);
        return;
    }

    tLista recorrido;
    recorridoAnchura(metro, origen, &recorrido);
    int total = longitudLista(recorrido);

    printf("Recorrido completado: %d estaciones visitadas desde %s.\n",
           total, obtenerNombre(&origen));
    printf("¿Cuántas estaciones deseas mostrar? (0 para todas): ");
    leerLineaEntrada(opcionStr, sizeof(opcionStr));
    int limite = atoi(opcionStr);
    if (limite <= 0 || limite > total) {
        limite = total;
    }

    printf("\nOrden de visita (mostrando %d de %d):\n", limite, total);
    tIteradorLista it;
    iniciarIteradorLista(recorrido, &it);
    int idx = 1;
    while (haySiguienteLista(it) && idx <= limite) {
        tElemento e = siguienteLista(&it);
        printf("  %3d. ", idx);
        mostrarElemento(e);
        printf("\n");
        idx++;
    }

    liberarLista(&recorrido);
}

static void calcularCamino(tGrafo metro) {
    char nombreOrigen[TAM_BUFFER];
    char nombreDestino[TAM_BUFFER];

    printf("\nEstación de origen: ");
    leerLineaEntrada(nombreOrigen, sizeof(nombreOrigen));
    printf("Estación de destino: ");
    leerLineaEntrada(nombreDestino, sizeof(nombreDestino));

    tElemento origen;
    tElemento destino;
    if (!buscarVerticePorNombre(metro, nombreOrigen, &origen)) {
        printf("La estación de origen \"%s\" NO existe en el grafo.\n", nombreOrigen);
        return;
    }
    if (!buscarVerticePorNombre(metro, nombreDestino, &destino)) {
        printf("La estación de destino \"%s\" NO existe en el grafo.\n", nombreDestino);
        return;
    }

    tLista camino;
    if (!buscarCamino(metro, origen, destino, &camino)) {
        printf("No existe un camino entre %s y %s.\n",
               obtenerNombre(&origen), obtenerNombre(&destino));
        liberarLista(&camino);
        return;
    }

    int paradas = longitudLista(camino) - 1;
    printf("\nCamino encontrado (%d %s, %d estaciones):\n",
           paradas, paradas == 1 ? "tramo" : "tramos", longitudLista(camino));

    tIteradorLista it;
    iniciarIteradorLista(camino, &it);
    int paso = 0;
    int lineaActual = 0;
    tElemento anterior;

    while (haySiguienteLista(it)) {
        tElemento actual = siguienteLista(&it);
        if (paso == 0) {
            printf("  %2d. ", paso);
            mostrarElemento(actual);
            printf("\n");
        } else {
            int lineaTramo = lineaActual > 0 && perteneceALinea(actual, lineaActual)
                                 ? lineaActual
                                 : lineaComun(anterior, actual);
            if (lineaActual > 0 && lineaTramo != lineaActual) {
                printf("      [Transbordo en %s: L%d -> L%d]\n",
                       obtenerNombre(&anterior), lineaActual, lineaTramo);
            }
            printf("  %2d. ", paso);
            mostrarElemento(actual);
            if (lineaTramo > 0) {
                printf("  -- por L%d", lineaTramo);
            }
            printf("\n");
            lineaActual = lineaTramo;
        }
        asignarElemento(&anterior, actual);
        paso++;
    }

    liberarLista(&camino);
}

static void mostrarResumen(tGrafo metro, int lineasCargadas, int lecturasTotales) {
    int vertices = numeroVertices(metro);
    int arcosDirigidos = numeroAristas(metro);

    printf("\n=== Resumen de la red del Metro de Madrid ===\n");
    printf("Líneas cargadas:              %d / %d\n", lineasCargadas, NUM_LINEAS_METRO);
    printf("Paradas leídas de ficheros:   %d\n", lecturasTotales);
    printf("Estaciones únicas (vértices): %d\n", vertices);
    printf("Conexiones no dirigidas:      %d\n", arcosDirigidos / 2);
    printf("Arcos dirigidos internos:     %d\n", arcosDirigidos);
}

static void mostrarMenu(void) {
    printf("\n============================================\n");
    printf("   PRÁCTICA GRAFOS - METRO DE MADRID (ED1)\n");
    printf("============================================\n");
    printf("1. Consultar estación\n");
    printf("2. Recorrido en anchura (BFS) desde una estación\n");
    printf("3. Calcular camino entre dos estaciones\n");
    printf("4. Mostrar resumen de la red\n");
    printf("0. Salir\n");
    printf("Selecciona una opción: ");
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    tGrafo metro;
    int lineasCargadas = 0;
    int lecturasTotales = 0;

    if (!cargarMetro(&metro, &lineasCargadas, &lecturasTotales) || esGrafoVacio(metro)) {
        fprintf(stderr, "Error: no se pudieron cargar las estaciones del Metro de Madrid.\n");
        liberarGrafo(&metro);
        return EXIT_FAILURE;
    }

    printf("Grafo cargado correctamente (%d líneas, %d estaciones únicas, %d conexiones).\n",
           lineasCargadas, numeroVertices(metro), numeroAristas(metro) / 2);
    printf("Nota: puedes escribir nombres sin tildes ni distinguir mayúsculas.\n");

    char entrada[TAM_BUFFER];
    int salir = 0;

    while (!salir) {
        mostrarMenu();
        leerLineaEntrada(entrada, sizeof(entrada));
        if (entrada[0] == '\0') {
            continue;
        }
        int opcion = atoi(entrada);
        switch (opcion) {
            case 1:
                consultarEstacion(metro);
                break;
            case 2:
                mostrarRecorridoAnchura(metro);
                break;
            case 3:
                calcularCamino(metro);
                break;
            case 4:
                mostrarResumen(metro, lineasCargadas, lecturasTotales);
                break;
            case 0:
                salir = 1;
                printf("Saliendo del programa.\n");
                break;
            default:
                printf("Opción no válida. Introduce un número entre 0 y 4.\n");
                break;
        }
    }

    liberarGrafo(&metro);
    return EXIT_SUCCESS;
}
