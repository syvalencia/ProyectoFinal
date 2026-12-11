#include "arbol.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static int leerEntero(const char *mensaje, int minimo, int maximo)
{
    char linea[100];
    char *final;
    long valor;

    printf("%s", mensaje);
    if (fgets(linea, sizeof(linea), stdin) == NULL) {
        return -1;
    }
    valor = strtol(linea, &final, 10);
    if (final == linea || (*final != '\n' && *final != '\0')) {
        printf("Entrada invalida.\n");
        return -1;
    }
    if (valor < minimo || valor > maximo) {
        printf("El valor debe estar entre %d y %d.\n", minimo, maximo);
        return -1;
    }
    return (int)valor;
}

static int leerFloat(const char *mensaje, float *peso)
{
    char linea[100];
    char *final;
    float valor;

    printf("%s", mensaje);
    if (fgets(linea, sizeof(linea), stdin) == NULL) {
        return 0;
    }
    valor = strtof(linea, &final);
    if (final == linea || (*final != '\n' && *final != '\0')) {
        printf("Entrada invalida.\n");
        return 0;
    }
    if (valor <= 0.0f) {
        printf("El peso debe ser mayor que cero.\n");
        return 0;
    }
    *peso = valor;
    return 1;
}

static int leerPuerto(char puertoDestino[50])
{
    printf("Puerto de destino: ");
    if (fgets(puertoDestino, 50, stdin) == NULL) {
        return 0;
    }
    size_t longitud = strlen(puertoDestino);
    if (longitud > 0 && puertoDestino[longitud - 1] == '\n') {
        puertoDestino[longitud - 1] = '\0';
    }
    if (puertoDestino[0] == '\0') {
        printf("El puerto no puede estar vacio.\n");
        return 0;
    }
    return 1;
}

static void mostrarMenu(void)
{
    printf("\nSISTEMA DE CONTENEDORES\n");
    printf("1. Registrar contenedor\n");
    printf("2. Buscar contenedor\n");
    printf("3. Actualizar estado\n");
    printf("4. Eliminar contenedor\n");
    printf("5. Contar contenedores\n");
    printf("6. Calcular peso total\n");
    printf("7. Consultar intervalo\n");
    printf("8. Buscar anterior y posterior\n");
    printf("9. Recorrido preorden\n");
    printf("10. Recorrido inorden\n");
    printf("11. Recorrido postorden\n");
    printf("12. Salir\n");
}

static void registrarContenedor(Contenedor **raiz)
{
    int identificador = generarIdentificadorUnico(*raiz);
    if (identificador < 0) {
        printf("No hay identificadores disponibles.\n");
        return;
    }

    float peso;
    char puertoDestino[50];
    if (!leerFloat("Peso en toneladas: ", &peso)) {
        return;
    }
    if (!leerPuerto(puertoDestino)) {
        return;
    }
    int estado = leerEntero("Estado (1 Recibido, 2 En almacenamiento, 3 Listo para embarque, 4 Despachado): ", 1, 4);
    if (estado < 1) {
        return;
    }

    Contenedor *nuevo = crearContenedor(identificador, peso, puertoDestino, estado);
    if (nuevo == NULL) {
        printf("Error: no se pudo asignar memoria.\n");
        return;
    }
    *raiz = insertarContenedor(*raiz, nuevo);
    printf("Contenedor registrado con identificador %d.\n", identificador);
}

static void buscarContenedorMenu(Contenedor *raiz)
{
    int identificador = leerEntero("Identificador: ", 1, 100);
    if (identificador < 1) {
        return;
    }
    Contenedor *contenedor = buscarContenedor(raiz, identificador);
    if (contenedor == NULL) {
        printf("No existe un contenedor con el identificador %d.\n", identificador);
        return;
    }
    printf("ID: %d | Peso: %.2f toneladas | Puerto: %s | Estado: %d\n",
           contenedor->identificador,
           contenedor->peso,
           contenedor->puertoDestino,
           contenedor->estado);
}

static void actualizarEstadoMenu(Contenedor *raiz)
{
    int identificador = leerEntero("Identificador: ", 1, 100);
    if (identificador < 1) {
        return;
    }
    if (buscarContenedor(raiz, identificador) == NULL) {
        printf("No existe un contenedor con el identificador %d.\n", identificador);
        return;
    }
    int estado = leerEntero("Nuevo estado (1 Recibido, 2 En almacenamiento, 3 Listo para embarque, 4 Despachado): ", 1, 4);
    if (estado < 1) {
        return;
    }
    actualizarEstado(raiz, identificador, estado);
    printf("Estado actualizado.\n");
}

static void eliminarContenedorMenu(Contenedor **raiz)
{
    int identificador = leerEntero("Identificador: ", 1, 100);
    if (identificador < 1) {
        return;
    }
    if (buscarContenedor(*raiz, identificador) == NULL) {
        printf("No existe un contenedor con el identificador %d.\n", identificador);
        return;
    }
    *raiz = eliminarContenedor(*raiz, identificador);
    printf("Contenedor eliminado.\n");
}

static void consultarIntervaloMenu(Contenedor *raiz)
{
    int minimo = leerEntero("Identificador minimo: ", 1, 100);
    if (minimo < 1) {
        return;
    }
    int maximo = leerEntero("Identificador maximo: ", 1, 100);
    if (maximo < 1) {
        return;
    }
    if (minimo > maximo) {
        printf("El minimo no puede ser mayor que el maximo.\n");
        return;
    }
    ResultadoIntervalo resultado = consultarIntervalo(raiz, minimo, maximo);
    printf("Cantidad: %d | Peso acumulado: %.2f toneladas\n",
           resultado.cantidad,
           resultado.pesoTotal);
}

static void consultarVecinos(Contenedor *raiz)
{
    int identificador = leerEntero("Identificador: ", 1, 100);
    if (identificador < 1) {
        return;
    }
    int anterior;
    int posterior;
    if (obtenerAnterior(raiz, identificador, &anterior)) {
        printf("Anterior: %d\n", anterior);
    } else {
        printf("No existe contenedor anterior.\n");
    }
    if (obtenerPosterior(raiz, identificador, &posterior)) {
        printf("Posterior: %d\n", posterior);
    } else {
        printf("No existe contenedor posterior.\n");
    }
}

int main(void)
{
    Contenedor *raiz = NULL;
    int opcion;

    srand((unsigned int)time(NULL));

    do {
        mostrarMenu();
        opcion = leerEntero("Seleccione una opcion: ", 1, 12);
        if (opcion < 1) {
            continue;
        }

        if (opcion == 1) {
            registrarContenedor(&raiz);
        } else if (opcion == 2) {
            buscarContenedorMenu(raiz);
        } else if (opcion == 3) {
            actualizarEstadoMenu(raiz);
        } else if (opcion == 4) {
            eliminarContenedorMenu(&raiz);
        } else if (opcion == 5) {
            printf("Contenedores registrados: %d\n", contarContenedores(raiz));
        } else if (opcion == 6) {
            printf("Peso total: %.2f toneladas\n", calcularPesoTotal(raiz));
        } else if (opcion == 7) {
            consultarIntervaloMenu(raiz);
        } else if (opcion == 8) {
            consultarVecinos(raiz);
        } else if (opcion == 9) {
            printf("\nRecorrido preorden:\n");
            recorrerPreorden(raiz);
        } else if (opcion == 10) {
            printf("\nRecorrido inorden:\n");
            recorrerInorden(raiz);
        } else if (opcion == 11) {
            printf("\nRecorrido postorden:\n");
            recorrerPostorden(raiz);
        }
    } while (opcion != 12);

    liberarArbolPostorden(raiz);
    raiz = NULL;
    printf("Memoria liberada. Programa finalizado.\n");
    return 0;
}
