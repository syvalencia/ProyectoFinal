#ifndef ARBOL_H
#define ARBOL_H

typedef struct Contenedor {
    int identificador;
    float peso;
    char puertoDestino[50];
    int estado;
    struct Contenedor *izquierdo;
    struct Contenedor *derecho;
} Contenedor;

typedef struct {
    int cantidad;
    float pesoTotal;
} ResultadoIntervalo;

Contenedor *crearContenedor(int identificador, float peso, const char *puertoDestino, int estado);
Contenedor *insertarContenedor(Contenedor *raiz, Contenedor *nuevo);
Contenedor *buscarContenedor(Contenedor *raiz, int identificador);
Contenedor *eliminarContenedor(Contenedor *raiz, int identificador);
int actualizarEstado(Contenedor *raiz, int identificador, int nuevoEstado);
int generarIdentificadorUnico(Contenedor *raiz);
int contarContenedores(Contenedor *raiz);
float calcularPesoTotal(Contenedor *raiz);
ResultadoIntervalo consultarIntervalo(Contenedor *raiz, int minimo, int maximo);
int obtenerAnterior(Contenedor *raiz, int identificador, int *anterior);
int obtenerPosterior(Contenedor *raiz, int identificador, int *posterior);
void recorrerPreorden(Contenedor *raiz);
void recorrerInorden(Contenedor *raiz);
void recorrerPostorden(Contenedor *raiz);
void liberarArbolPostorden(Contenedor *raiz);

#endif
