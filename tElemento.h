#ifndef PRACTICAMETRO_TELEMENTO_H
#define PRACTICAMETRO_TELEMENTO_H

#define MAX_NOMBRE 100
#define MAX_LINEAS 12

typedef struct {
    char nombre[MAX_NOMBRE];
    int lineas[MAX_LINEAS];
    int numLineas;
} tElemento;

/* Constructores y asignación */
tElemento crearElemento(const char* nombre);
tElemento crearElementoConLinea(const char* nombre, int linea);
void asignarElemento(tElemento* destino, tElemento origen);

/* Comparación */
int igualElemento(tElemento a, tElemento b);
int igualNombreNormalizado(const char* a, const char* b);

/* Gestión de líneas */
void agregarLinea(tElemento* e, int linea);
void fusionarLineas(tElemento* destino, tElemento origen);
int perteneceALinea(tElemento e, int linea);
int lineaComun(tElemento a, tElemento b);

/* Consultas */
const char* obtenerNombre(const tElemento* e);
int obtenerNumLineas(tElemento e);
int obtenerLinea(tElemento e, int indice);

/* Visualización */
void mostrarLineas(tElemento e);
void mostrarElemento(tElemento e);

#endif /* PRACTICAMETRO_TELEMENTO_H */
