# Sistema de gestion de contenedores

Aplicacion modular en lenguaje C que administra contenedores mediante un arbol binario de busqueda.

## Integrantes

- Trabajo individual
- Nombre completo: pendiente de completar

## Requisitos

- GCC
- Sistema operativo Windows o Linux

## Compilacion

Ejecutar desde la raiz del proyecto:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic arbol.c main.c -o contenedores.exe
```

## Ejecucion

```powershell
.\contenedores.exe
```

En Linux, reemplazar el nombre del ejecutable por `contenedores`.

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic arbol.c main.c -o contenedores
./contenedores
```

## Funcionalidades

El programa permite registrar, buscar, actualizar, eliminar y contar contenedores. Tambien calcula peso total, consulta intervalos de identificadores, determina el anterior y posterior, y muestra los recorridos preorden, inorden y postorden.

Los identificadores se generan aleatoriamente entre 1 y 100 sin repetirlos. Los estados admitidos son:

1. Recibido
2. En almacenamiento
3. Listo para embarque
4. Despachado

## Recorridos

- Preorden: muestra la estructura en el mismo orden en que se visita cada nodo y sus hijos.
- Inorden: genera el inventario ordenado por identificador porque en un ABB visita primero las claves menores y luego las mayores.
- Postorden: libera la memoria recorriendo primero los subarboles izquierdo y derecho y luego el nodo actual.

## Evidencia de compilacion

```text
Comando:
gcc -std=c11 -Wall -Wextra -Wpedantic arbol.c main.c -o contenedores.exe

Evidencia:
Compilacion sin errores ni advertencias.
```

## Evidencia de ejecucion

La prueba manual debe ejecutarse con el reloj visible en la pantalla y guardar capturas propias para las siguientes acciones:

- RF01 registro de contenedores.
- RF02 identificadores aleatorios unicos.
- RF03 busqueda existente y inexistente.
- RF04 actualizacion de estado.
- RF05 recorridos preorden, inorden y postorden.
- RF06 conteo de contenedores.
- RF07 peso total.
- RF08 eliminacion de un nodo hoja, con un hijo y con dos hijos.
- RF09 consulta por intervalo existente e inexistente.
- RF10 anterior y posterior existente e inexistente.
- Entrada no valida y intervalo invalido.
- Fin del programa y liberacion del arbol.
