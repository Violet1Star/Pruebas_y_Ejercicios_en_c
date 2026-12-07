/* ============================================================================
 * EJEMPLOS DE PROGRAMACIÓN EN C: PUNTEROS Y ARREGLOS DE PUNTEROS
 * Compatible con Windows (MinGW/MSVC) y Linux (GCC/Clang)
 * ============================================================================ */

#include <stdio.h>

/* ----------------------------------------------------------------------------
 * Compatibilidad multiplataforma para pausar la consola (reemplazo de conio.h)
 * En tus apuntes originales se usa #include <conio.h> y getche(), que son
 * exclusivos de compiladores antiguos de Windows/DOS y fallan en Linux.
 * ---------------------------------------------------------------------------- */
#ifdef _WIN32
    #include <conio.h>
    #define PAUSAR() getche()
#else
    /* En Linux/macOS usamos getchar() estándar */
    #define PAUSAR() getchar()
#endif

/* ============================================================================
 * EJEMPLO 1: Introducción a Punteros (Imagen 2)
 * ============================================================================ */
void ejemplo1(void) {
    printf("=== EJEMPLO 1 ===\n");
    int Var1 = 10;
    int *Pentero = &Var1;

    printf("Valor de la variable: %d\n", Var1);
    *Pentero = 30;
    printf("\n\n\nValor de la variable: %d\n", Var1);

    printf("Presiona una tecla para continuar...");
    PAUSAR();
    printf("\n\n");
}

/* ============================================================================
 * EJEMPLO 2: Direcciones de memoria y desreferenciación (Imagen 1)
 * Nota: Se corrigió el especificador %p (en minúscula), el salto de línea \n,
 * y el punto y coma faltante en PP = &P;
 * ============================================================================ */
void ejemplo2(void) {
    printf("=== EJEMPLO 2 ===\n");
    int P = 50, P2 = 50, *PP;
    PP = &P;

    printf("Direccion de P: %p\n", (void *)PP);
    printf("Valor de P: %d\n", *PP);

    printf("Presiona una tecla para continuar...");
    PAUSAR();
    printf("\n\n");
}

/* ============================================================================
 * EJEMPLO 3: Aritmética de punteros con arreglos (Imagen 3 - derecha)
 * Nota: En el cuaderno aparece 'q' sin declarar; se declara 'int q = 99;'
 * para que compile sin errores.
 * ============================================================================ */
void ejemplo3(void) {
    printf("=== EJEMPLO 3 ===\n");
    int a[3] = {1, 2, 3};
    int *P;
    int q = 99;

    P = a;        /* Apunta al primer elemento: a[0] */
    P = &a[0];    /* Equivalente a la línea anterior */
    *P = 5;       /* Modifica a[0] a 5 */
    *(P + 2) = q; /* Modifica a[2] al valor de q (99) */

    printf("Arreglo modificado: [%d, %d, %d]\n\n", a[0], a[1], a[2]);
}

/* ============================================================================
 * EJEMPLO 4 y 5: Matriz de punteros a enteros (Imagen 3 - centro/izq e Imagen 4)
 * ============================================================================ */
void ejemplo4_y_5(void) {
    printf("=== EJEMPLOS 4 Y 5 ===\n");
    /* Declaración de una matriz de 20 punteros a enteros y una variable entera */
    int *Pint[20], a;

    a = 20;
    Pint[3] = &a;

    printf("Se muestra el #: %d\n\n", *Pint[3]);
}

/* ============================================================================
 * EJEMPLO 6: Matriz de cadenas de caracteres vs. Arreglo de punteros (Imagen 4)
 * ============================================================================ */
void ejemplo6(void) {
    printf("=== EJEMPLO 6 ===\n");
    /* Declaraciones equivalentes para listas de cadenas */
    char dias_matriz[][10] = {"Domingo", "Lunes", "Martes"};
    char *dias_punteros[]  = {"Domingo", "Lunes", "Martes"};

    printf("Con matriz bidimensional: %s\n", dias_matriz[1]);
    printf("Con arreglo de punteros:  %s\n\n", dias_punteros[1]);
}

/* ============================================================================
 * FUNCIÓN PRINCIPAL (Estándar int main para Windows y Linux)
 * ============================================================================ */
int main(void) {
    //ejemplo1();
    //ejemplo2();
    //ejemplo3();
    //ejemplo4_y_5();
    //ejemplo6();
    return 0;
}