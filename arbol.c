#include "arbol.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *nombreEstado(int estado)
{
    if (estado == 1) {
        return "Recibido";
    }
    if (estado == 2) {
        return "En almacenamiento";
    }
    if (estado == 3) {
        return "Listo para embarque";
    }
    if (estado == 4) {
        return "Despachado";
    }
    return "Estado no valido";
}

static void mostrarContenedor(const Contenedor *contenedor)
{
    printf("ID: %d | Peso: %.2f toneladas | Puerto: %s | Estado: %s\n",
           contenedor->identificador,
           contenedor->peso,
           contenedor->puertoDestino,
           nombreEstado(contenedor->estado));
}

static Contenedor *buscarMinimo(Contenedor *raiz)
{
    while (raiz != NULL && raiz->izquierdo != NULL) {
        raiz = raiz->izquierdo;
    }
    return raiz;
}

Contenedor *crearContenedor(int identificador, float peso, const char *puertoDestino, int estado)
{
    Contenedor *nuevo = (Contenedor *)malloc(sizeof(Contenedor));
    if (nuevo == NULL) {
        return NULL;
    }

    nuevo->identificador = identificador;
    nuevo->peso = peso;
    snprintf(nuevo->puertoDestino, sizeof(nuevo->puertoDestino), "%s", puertoDestino);
    nuevo->estado = estado;
    nuevo->izquierdo = NULL;
    nuevo->derecho = NULL;
    return nuevo;
}

Contenedor *insertarContenedor(Contenedor *raiz, Contenedor *nuevo)
{
    if (raiz == NULL) {
        return nuevo;
    }
    if (nuevo->identificador < raiz->identificador) {
        raiz->izquierdo = insertarContenedor(raiz->izquierdo, nuevo);
    } else if (nuevo->identificador > raiz->identificador) {
        raiz->derecho = insertarContenedor(raiz->derecho, nuevo);
    }
    return raiz;
}

Contenedor *buscarContenedor(Contenedor *raiz, int identificador)
{
    if (raiz == NULL || raiz->identificador == identificador) {
        return raiz;
    }
    if (identificador < raiz->identificador) {
        return buscarContenedor(raiz->izquierdo, identificador);
    }
    return buscarContenedor(raiz->derecho, identificador);
}

Contenedor *eliminarContenedor(Contenedor *raiz, int identificador)
{
    if (raiz == NULL) {
        return NULL;
    }

    if (identificador < raiz->identificador) {
        raiz->izquierdo = eliminarContenedor(raiz->izquierdo, identificador);
    } else if (identificador > raiz->identificador) {
        raiz->derecho = eliminarContenedor(raiz->derecho, identificador);
    } else {
        if (raiz->izquierdo == NULL) {
            Contenedor *temporal = raiz->derecho;
            free(raiz);
            return temporal;
        }
        if (raiz->derecho == NULL) {
            Contenedor *temporal = raiz->izquierdo;
            free(raiz);
            return temporal;
        }

        Contenedor *sucesor = buscarMinimo(raiz->derecho);
        raiz->identificador = sucesor->identificador;
        raiz->peso = sucesor->peso;
        snprintf(raiz->puertoDestino, sizeof(raiz->puertoDestino), "%s", sucesor->puertoDestino);
        raiz->estado = sucesor->estado;
        raiz->derecho = eliminarContenedor(raiz->derecho, sucesor->identificador);
    }
    return raiz;
}

int actualizarEstado(Contenedor *raiz, int identificador, int nuevoEstado)
{
    Contenedor *contenedor = buscarContenedor(raiz, identificador);
    if (contenedor == NULL) {
        return 0;
    }
    contenedor->estado = nuevoEstado;
    return 1;
}

int generarIdentificadorUnico(Contenedor *raiz)
{
    if (contarContenedores(raiz) >= 100) {
        return -1;
    }

    int identificador;
    do {
        identificador = (rand() % 100) + 1;
    } while (buscarContenedor(raiz, identificador) != NULL);
    return identificador;
}

int contarContenedores(Contenedor *raiz)
{
    if (raiz == NULL) {
        return 0;
    }
    return 1 + contarContenedores(raiz->izquierdo) + contarContenedores(raiz->derecho);
}

float calcularPesoTotal(Contenedor *raiz)
{
    if (raiz == NULL) {
        return 0.0f;
    }
    return raiz->peso + calcularPesoTotal(raiz->izquierdo) + calcularPesoTotal(raiz->derecho);
}

ResultadoIntervalo consultarIntervalo(Contenedor *raiz, int minimo, int maximo)
{
    ResultadoIntervalo resultado = {0, 0.0f};
    if (raiz == NULL) {
        return resultado;
    }
    if (raiz->identificador > minimo) {
        ResultadoIntervalo izquierdo = consultarIntervalo(raiz->izquierdo, minimo, maximo);
        resultado.cantidad += izquierdo.cantidad;
        resultado.pesoTotal += izquierdo.pesoTotal;
    }
    if (raiz->identificador >= minimo && raiz->identificador <= maximo) {
        resultado.cantidad++;
        resultado.pesoTotal += raiz->peso;
        mostrarContenedor(raiz);
    }
    if (raiz->identificador < maximo) {
        ResultadoIntervalo derecho = consultarIntervalo(raiz->derecho, minimo, maximo);
        resultado.cantidad += derecho.cantidad;
        resultado.pesoTotal += derecho.pesoTotal;
    }
    return resultado;
}

int obtenerAnterior(Contenedor *raiz, int identificador, int *anterior)
{
    *anterior = -1;
    int encontrado = 0;
    while (raiz != NULL) {
        if (raiz->identificador < identificador) {
            *anterior = raiz->identificador;
            encontrado = 1;
            raiz = raiz->derecho;
        } else {
            raiz = raiz->izquierdo;
        }
    }
    return encontrado;
}

int obtenerPosterior(Contenedor *raiz, int identificador, int *posterior)
{
    *posterior = -1;
    int encontrado = 0;
    while (raiz != NULL) {
        if (raiz->identificador > identificador) {
            *posterior = raiz->identificador;
            encontrado = 1;
            raiz = raiz->izquierdo;
        } else {
            raiz = raiz->derecho;
        }
    }
    return encontrado;
}

void recorrerPreorden(Contenedor *raiz)
{
    if (raiz == NULL) {
        return;
    }
    mostrarContenedor(raiz);
    recorrerPreorden(raiz->izquierdo);
    recorrerPreorden(raiz->derecho);
}

void recorrerInorden(Contenedor *raiz)
{
    if (raiz == NULL) {
        return;
    }
    recorrerInorden(raiz->izquierdo);
    mostrarContenedor(raiz);
    recorrerInorden(raiz->derecho);
}

void recorrerPostorden(Contenedor *raiz)
{
    if (raiz == NULL) {
        return;
    }
    recorrerPostorden(raiz->izquierdo);
    recorrerPostorden(raiz->derecho);
    mostrarContenedor(raiz);
}

void liberarArbolPostorden(Contenedor *raiz)
{
    if (raiz == NULL) {
        return;
    }
    liberarArbolPostorden(raiz->izquierdo);
    liberarArbolPostorden(raiz->derecho);
    free(raiz);
}
