#include <stdio.h>
#include <stdlib.h>

void limpiar_buffer_teclado(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int leer_entero_seguro(void) {
    int num;
    while (scanf("%d", &num) != 1) {
        limpiar_buffer_teclado();
        printf("Entrada invalida, intente de nuevo: ");
        fflush(stdout);
    }
    limpiar_buffer_teclado();
    return num;
}

//-------------------- EJERCICIO 1 ------------------------//

int suma_diagonales_rec(int *base, int n, int idx, int acumulado) {
    int *ptr_principal;
    int *ptr_secundaria;

    if (idx >= n) {
        return acumulado;
    }

    ptr_principal = base + (idx * n + idx);
    ptr_secundaria = base + (idx * n + (n - 1 - idx));

    if (idx == (n - 1 - idx)) {
        acumulado += *ptr_principal;
    } else {
        acumulado += *ptr_principal + *ptr_secundaria;
    }

    return suma_diagonales_rec(base, n, idx + 1, acumulado);
}

void ejercicio_1(void) {
    int n, i, j, total;
    int *matriz;
    int *actual;

    printf("\n[EJERCICIO 1] Suma de diagonales recursiva con punteros\n");
    do {
        printf("Ingrese el tamano n de la matriz cuadrada (1 a 10): ");
        fflush(stdout);
        n = leer_entero_seguro();
    } while (n < 1 || n > 10);

    matriz = (int *)malloc(n * n * 4);
    if (matriz == NULL) {
        printf("Error al asignar memoria.\n");
        return;
    }

    printf("Ingrese los %d elementos de la matriz:\n", n * n);
    actual = matriz;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("Elemento (%d, %d): ", i, j);
            fflush(stdout);
            *actual = leer_entero_seguro();
            actual++;
        }
    }

    total = suma_diagonales_rec(matriz, n, 0, 0);
    printf("Suma total de diagonal principal y secundaria: %d\n", total);

    free(matriz);
}

//-------------------- EJERCICIO 2 ------------------------//

int busqueda_lineal(int *base, int total_elems, int clave) {
    int i;
    int *ptr = base;
    for (i = 0; i < total_elems; i++) {
        if (*ptr == clave) {
            return i;
        }
        ptr++;
    }
    return -1;
}

int busqueda_binaria(int *base, int total_elems, int clave) {
    int izq = 0;
    int der = total_elems - 1;
    int medio;
    int *ptr_medio;

    while (izq <= der) {
        medio = izq + (der - izq) / 2;
        ptr_medio = base + medio;
        if (*ptr_medio == clave) {
            return medio;
        }
        if (*ptr_medio < clave) {
            izq = medio + 1;
        } else {
            der = medio - 1;
        }
    }
    return -1;
}

void ejercicio_2(void) {
    int filas, cols, total_elems, idx, clave, metodo;
    int *matriz;
    int *ptr;
    int (*buscar_fn)(int *, int, int);

    printf("\n[EJERCICIO 2] Busqueda en matriz con punteros a funciones\n");
    do {
        printf("Ingrese numero de filas (1 a 10): ");
        fflush(stdout);
        filas = leer_entero_seguro();
    } while (filas < 1 || filas > 10);

    do {
        printf("Ingrese numero de columnas (1 a 10): ");
        fflush(stdout);
        cols = leer_entero_seguro();
    } while (cols < 1 || cols > 10);

    total_elems = filas * cols;
    matriz = (int *)malloc(total_elems * 4);
    if (matriz == NULL) {
        printf("Error al asignar memoria.\n");
        return;
    }

    printf("Ingrese los elementos de la matriz (si usara binaria, ingreselos ordenados):\n");
    ptr = matriz;
    for (idx = 0; idx < total_elems; idx++) {
        printf("Posicion %d (fila %d, col %d): ", idx, idx / cols, idx % cols);
        fflush(stdout);
        *ptr = leer_entero_seguro();
        ptr++;
    }

    printf("Ingrese el numero a buscar: ");
    fflush(stdout);
    clave = leer_entero_seguro();

    do {
        printf("Elija estrategia (1 = Lineal, 2 = Binaria): ");
        fflush(stdout);
        metodo = leer_entero_seguro();
    } while (metodo != 1 && metodo != 2);

    if (metodo == 1) {
        buscar_fn = busqueda_lineal;
    } else {
        buscar_fn = busqueda_binaria;
    }

    idx = buscar_fn(matriz, total_elems, clave);
    if (idx != -1) {
        printf("Numero %d encontrado en indice lineal %d -> fila %d, columna %d.\n",
               clave, idx, idx / cols, idx % cols);
    } else {
        printf("El numero %d no se encuentra en la matriz.\n", clave);
    }

    free(matriz);
}

//-------------------- EJERCICIO 3 ------------------------//

void caminos_rec(char *grid, int filas, int cols, int f, int c, int *paso_f, int *paso_c, int profundidad) {
    int k;
    char *celda = grid + (f * cols + c);

    *(paso_f + profundidad) = f;
    *(paso_c + profundidad) = c;

    if (f == filas - 1 && c == cols - 1) {
        printf("Ruta: ");
        for (k = 0; k <= profundidad; k++) {
            int rf = *(paso_f + k);
            int rc = *(paso_c + k);
            printf("(%d,%d:%c)", rf, rc, *(grid + (rf * cols + rc)));
            if (k < profundidad) {
                printf(" -> ");
            }
        }
        printf("\n");
        return;
    }

    if (celda != NULL && f + 1 < filas) {
        caminos_rec(grid, filas, cols, f + 1, c, paso_f, paso_c, profundidad + 1);
    }
    if (celda != NULL && c + 1 < cols) {
        caminos_rec(grid, filas, cols, f, c + 1, paso_f, paso_c, profundidad + 1);
    }
}

void ejercicio_3(void) {
    int filas = 3;
    int cols = 3;
    char *grid;
    char *p;
    int *paso_f;
    int *paso_c;
    char letras[9] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I'};
    int i;

    printf("\n[EJERCICIO 3] Recorrido recursivo de caminos en matriz de caracteres\n");
    grid = (char *)malloc(filas * cols * 1);
    paso_f = (int *)malloc((filas + cols) * 4);
    paso_c = (int *)malloc((filas + cols) * 4);

    if (grid == NULL || paso_f == NULL || paso_c == NULL) {
        printf("Error al asignar memoria.\n");
        free(grid);
        free(paso_f);
        free(paso_c);
        return;
    }

    p = grid;
    for (i = 0; i < filas * cols; i++) {
        *p = letras[i];
        p++;
    }

    printf("Matriz 3x3:\n");
    for (i = 0; i < filas * cols; i++) {
        printf("%c ", *(grid + i));
        if ((i + 1) % cols == 0) {
            printf("\n");
        }
    }

    caminos_rec(grid, filas, cols, 0, 0, paso_f, paso_c, 0);

    free(grid);
    free(paso_f);
    free(paso_c);
}

//-------------------- EJERCICIO 4 ------------------------//

int op_sumar(int valor, int operando) {
    return valor + operando;
}

int op_restar(int valor, int operando) {
    return valor - operando;
}

int op_multiplicar(int valor, int operando) {
    return valor * operando;
}

void aplicar_operacion_matriz(int *base, int total_elems, int operando, int (*operacion)(int, int)) {
    int i;
    int *ptr = base;
    for (i = 0; i < total_elems; i++) {
        *ptr = operacion(*ptr, operando);
        ptr++;
    }
}

void ejercicio_4(void) {
    int filas = 2;
    int cols = 3;
    int total_elems = filas * cols;
    int *matriz;
    int *ptr;
    int i, opcion, operando;
    int (*fn_op)(int, int);

    printf("\n[EJERCICIO 4] Operaciones sobre matriz con punteros a funciones\n");
    matriz = (int *)malloc(total_elems * 4);
    if (matriz == NULL) {
        printf("Error al asignar memoria.\n");
        return;
    }

    ptr = matriz;
    for (i = 0; i < total_elems; i++) {
        *ptr = (i + 1) * 2;
        ptr++;
    }

    printf("Matriz inicial (2x3):\n");
    for (i = 0; i < total_elems; i++) {
        printf("%4d", *(matriz + i));
        if ((i + 1) % cols == 0) {
            printf("\n");
        }
    }

    do {
        printf("Seleccione operacion (1 = Sumar, 2 = Restar, 3 = Multiplicar): ");
        fflush(stdout);
        opcion = leer_entero_seguro();
    } while (opcion < 1 || opcion > 3);

    printf("Ingrese el valor operando: ");
    fflush(stdout);
    operando = leer_entero_seguro();

    if (opcion == 1) {
        fn_op = op_sumar;
    } else if (opcion == 2) {
        fn_op = op_restar;
    } else {
        fn_op = op_multiplicar;
    }

    aplicar_operacion_matriz(matriz, total_elems, operando, fn_op);

    printf("Matriz resultante:\n");
    for (i = 0; i < total_elems; i++) {
        printf("%4d", *(matriz + i));
        if ((i + 1) % cols == 0) {
            printf("\n");
        }
    }

    free(matriz);
}

//-------------------- EJERCICIO 5 ------------------------//

int tiene_divisor_rec(int num, int divisor) {
    if (divisor * divisor > num) {
        return 0;
    }
    if (num % divisor == 0) {
        return 1;
    }
    return tiene_divisor_rec(num, divisor + 1);
}

int es_primo_entero(int num) {
    if (num <= 1) {
        return 0;
    }
    if (tiene_divisor_rec(num, 2)) {
        return 0;
    }
    return 1;
}

int contar_primos_matriz_rec(int *actual, int restantes, int conteo) {
    int suma_actual;
    if (restantes <= 0) {
        return conteo;
    }
    suma_actual = es_primo_entero(*actual) ? 1 : 0;
    return contar_primos_matriz_rec(actual + 1, restantes - 1, conteo + suma_actual);
}

void ejercicio_5(void) {
    int filas, cols, total_elems, i, total_primos;
    int *matriz;
    int *ptr;

    printf("\n[EJERCICIO 5] Conteo recursivo de numeros primos en matriz\n");
    do {
        printf("Ingrese numero de filas (1 a 10): ");
        fflush(stdout);
        filas = leer_entero_seguro();
    } while (filas < 1 || filas > 10);

    do {
        printf("Ingrese numero de columnas (1 a 10): ");
        fflush(stdout);
        cols = leer_entero_seguro();
    } while (cols < 1 || cols > 10);

    total_elems = filas * cols;
    matriz = (int *)malloc(total_elems * 4);
    if (matriz == NULL) {
        printf("Error al asignar memoria.\n");
        return;
    }

    ptr = matriz;
    for (i = 0; i < total_elems; i++) {
        printf("Ingrese valor para (%d, %d): ", i / cols, i % cols);
        fflush(stdout);
        *ptr = leer_entero_seguro();
        ptr++;
    }

    total_primos = contar_primos_matriz_rec(matriz, total_elems, 0);
    printf("Total de numeros primos encontrados: %d\n", total_primos);

    free(matriz);
}

//------------------------------FUNCION PRINCIPAL----------------------------//

int main(void) {
    printf("=== GUIA DE PUNTEROS, FUNCIONES Y MATRICES ===\n");

    ejercicio_1();
    ejercicio_2();
    ejercicio_3();
    ejercicio_4();
    ejercicio_5();

    printf("\n=== FIN DE LOS 5 EJERCICIOS ===\n");
    return 0;
}