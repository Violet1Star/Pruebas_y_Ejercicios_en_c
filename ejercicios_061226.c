#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Comprendiendo conceptos de recursividad 1

void llenar_rec(int mat[3][3], int idx, int val) {
    if (idx >= 9) return; // Caso base: ya se llenaron las 9 celdas (3x3)

    int fila = idx / 3;
    int col  = idx % 3;
    mat[fila][col] = val;

    llenar_rec(mat, idx + 1, val + 1); // Siguiente celda

}

void numeros_aleatorios(int cantidad, int i) {
    if (i >= cantidad) return;
    printf("|%d|", rand() % 9 + 1);

    numeros_aleatorios(cantidad, i + 1);
}

void matriz_aleatoria(int mat[3][3], int idx) {
    if (idx >= 9) return; // Caso base: ya se llenaron las 9 celdas (3x3)

    int fila = idx / 3;
    int col  = idx % 3;
    mat[fila][col] = rand() % 9 + 1;

    matriz_aleatoria(mat, idx + 1); // Siguiente celda

}

int main(void) {

    srand((unsigned)time(NULL));
    int mat[3][3] = {0};

    printf("Matriz hecha con recursividad:\n");

    llenar_rec(mat, 0, 1);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("|%d|", mat[i][j]);
        }
        printf("\n");
    }

    printf("\n\nNumeros aleatorios hechos con recursividad:\n");

    numeros_aleatorios(5, 0);

    printf("\n\nNumeros aleatorios en matriz hechos con recursividad:\n");

    matriz_aleatoria(mat, 0);

        for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("|%d|", mat[i][j]);
        }
        printf("\n");
    }

#ifdef _WIN32
        printf("\nPresiona Enter para cerrar...");
        getchar();
#endif

    return 0;
}