#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void limpiar_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int leer_entero(void) {
    int x;
    while (scanf("%d", &x) != 1) {
        limpiar_buffer();
        printf("Entrada invalida, ingrese un entero: ");
        fflush(stdout);
    }
    limpiar_buffer();
    return x;
}

double leer_real(void) {
    double x;
    while (scanf("%lf", &x) != 1) {
        limpiar_buffer();
        printf("Entrada invalida, ingrese un numero: ");
        fflush(stdout);
    }
    limpiar_buffer();
    return x;
}

void leer_texto(char *cad, int max_chars) {
    if (fgets(cad, max_chars, stdin) != NULL) {
        cad[strcspn(cad, "\r\n")] = '\0';
    } else {
        cad[0] = '\0';
    }
}

//-------------------- EJERCICIO 1 ------------------------//

void ejercicio_1(void) {
    int orig[5];
    int doble[5];
    int i;

    printf("\n[EJERCICIO 1] Copiar 5 numeros multiplicados por 2\n");
    for (i = 0; i < 5; i++) {
        printf("Ingrese numero %d: ", i + 1);
        fflush(stdout);
        orig[i] = leer_entero();
        doble[i] = orig[i] * 2;
    }

    printf("Segundo array (multiplicados por 2): ");
    for (i = 0; i < 5; i++) {
        printf("%d ", doble[i]);
    }
    printf("\n");
}

//-------------------- EJERCICIO 2 ------------------------//

void ejercicio_2(void) {
    int orig[5];
    int doble[5];
    int todos[10];
    int i, j, temp;

    printf("\n[EJERCICIO 2] 5 numeros, dobles y todos ordenados en un tercer array\n");
    for (i = 0; i < 5; i++) {
        printf("Ingrese numero %d: ", i + 1);
        fflush(stdout);
        orig[i] = leer_entero();
        doble[i] = orig[i] * 2;
        todos[i] = orig[i];
        todos[i + 5] = doble[i];
    }

    for (i = 0; i < 10 - 1; i++) {
        for (j = 0; j < 10 - 1 - i; j++) {
            if (todos[j] > todos[j + 1]) {
                temp = todos[j];
                todos[j] = todos[j + 1];
                todos[j + 1] = temp;
            }
        }
    }

    printf("Todos los elementos ordenados: ");
    for (i = 0; i < 10; i++) {
        printf("%d ", todos[i]);
    }
    printf("\n");
}

//-------------------- EJERCICIO 3 ------------------------//

void ejercicio_3(void) {
    double nums[10];
    double suma = 0.0;
    int i;

    printf("\n[EJERCICIO 3] Media de 10 numeros\n");
    for (i = 0; i < 10; i++) {
        printf("Ingrese numero %d: ", i + 1);
        fflush(stdout);
        nums[i] = leer_real();
        suma += nums[i];
    }

    printf("Media: %.2f\n", suma / 10.0);
}

//-------------------- EJERCICIO 4 ------------------------//

void ejercicio_4(void) {
    int nums[8] = {15, -4, 0, -22, 8, -1, 33, -9};
    int i, j, temp;

    printf("\n[EJERCICIO 4] Positivos y negativos ordenados\n");
    for (i = 0; i < 8 - 1; i++) {
        for (j = 0; j < 8 - 1 - i; j++) {
            if (nums[j] > nums[j + 1]) {
                temp = nums[j];
                nums[j] = nums[j + 1];
                nums[j + 1] = temp;
            }
        }
    }

    printf("Array ordenado: ");
    for (i = 0; i < 8; i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");
}

//-------------------- EJERCICIO 5 ------------------------//

void ejercicio_5(void) {
    char tablero[8][8] = {
        {'T', 'C', 'A', 'M', 'R', 'A', 'C', 'T'},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'T', 'C', 'A', 'M', 'R', 'A', 'C', 'T'}
    };
    int f, c;

    printf("\n[EJERCICIO 5] Tablero de ajedrez (P, T, C, A, R, M)\n");
    for (f = 0; f < 8; f++) {
        printf("Fila %d: ", 8 - f);
        for (c = 0; c < 8; c++) {
            printf("%c ", tablero[f][c]);
        }
        printf("\n");
    }
}

//-------------------- EJERCICIO 6 ------------------------//

void ejercicio_6(void) {
    char nombres[20][40];
    double notas[20];
    char buscado[40];
    int i, opcion, encontrado, idx_max, idx_min, cont_susp;
    double nueva_nota, suma_total, suma_susp;

    printf("\n[EJERCICIO 6] Gestion de notas de 20 alumnos\n");
    for (i = 0; i < 20; i++) {
        printf("Alumno %d nombre: ", i + 1);
        fflush(stdout);
        leer_texto(nombres[i], 40);
        do {
            printf("Nota de %s (0 a 10): ", nombres[i]);
            fflush(stdout);
            notas[i] = leer_real();
        } while (notas[i] < 0.0 || notas[i] > 10.0);
    }

    do {
        printf("\nMenu alumnos:\n");
        printf("1. Buscar un alumno\n");
        printf("2. Modificar su nota\n");
        printf("3. Media de todas las notas\n");
        printf("4. Media de notas menores de 5\n");
        printf("5. Alumno con mejor nota\n");
        printf("6. Alumno con peor nota\n");
        printf("0. Salir del ejercicio 6\n");
        printf("Opcion: ");
        fflush(stdout);
        opcion = leer_entero();

        if (opcion == 1) {
            printf("Nombre a buscar: ");
            fflush(stdout);
            leer_texto(buscado, 40);
            encontrado = 0;
            for (i = 0; i < 20; i++) {
                if (strcmp(nombres[i], buscado) == 0) {
                    printf("Encontrado: %s -> Nota: %.2f\n", nombres[i], notas[i]);
                    encontrado = 1;
                }
            }
            if (!encontrado) {
                printf("No se encontro al alumno.\n");
            }
        } else if (opcion == 2) {
            printf("Nombre del alumno a modificar: ");
            fflush(stdout);
            leer_texto(buscado, 40);
            encontrado = 0;
            for (i = 0; i < 20; i++) {
                if (strcmp(nombres[i], buscado) == 0) {
                    do {
                        printf("Nueva nota para %s (0 a 10): ", nombres[i]);
                        fflush(stdout);
                        nueva_nota = leer_real();
                    } while (nueva_nota < 0.0 || nueva_nota > 10.0);
                    notas[i] = nueva_nota;
                    printf("Nota actualizada.\n");
                    encontrado = 1;
                }
            }
            if (!encontrado) {
                printf("Alumno no encontrado.\n");
            }
        } else if (opcion == 3) {
            suma_total = 0.0;
            for (i = 0; i < 20; i++) {
                suma_total += notas[i];
            }
            printf("Media general: %.2f\n", suma_total / 20.0);
        } else if (opcion == 4) {
            suma_susp = 0.0;
            cont_susp = 0;
            for (i = 0; i < 20; i++) {
                if (notas[i] < 5.0) {
                    suma_susp += notas[i];
                    cont_susp++;
                }
            }
            if (cont_susp > 0) {
                printf("Media de notas < 5: %.2f\n", suma_susp / cont_susp);
            } else {
                printf("No hay notas menores de 5.\n");
            }
        } else if (opcion == 5) {
            idx_max = 0;
            for (i = 1; i < 20; i++) {
                if (notas[i] > notas[idx_max]) {
                    idx_max = i;
                }
            }
            printf("Mejor nota: %s con %.2f\n", nombres[idx_max], notas[idx_max]);
        } else if (opcion == 6) {
            idx_min = 0;
            for (i = 1; i < 20; i++) {
                if (notas[i] < notas[idx_min]) {
                    idx_min = i;
                }
            }
            printf("Peor nota: %s con %.2f\n", nombres[idx_min], notas[idx_min]);
        }
    } while (opcion != 0);
}

//-------------------- EJERCICIO 7 ------------------------//

void ejercicio_7(void) {
    double notas[3][5][2];
    int curso, alumno, asig, opcion, aprobados, suspensos;
    double suma;

    printf("\n[EJERCICIO 7] Escuela: 3 cursos, 5 alumnos, 2 asignaturas\n");
    for (curso = 0; curso < 3; curso++) {
        for (alumno = 0; alumno < 5; alumno++) {
            for (asig = 0; asig < 2; asig++) {
                printf("Curso %d, Alumno %d, Asignatura %d: ", curso + 1, alumno + 1, asig + 1);
                fflush(stdout);
                notas[curso][alumno][asig] = leer_real();
            }
        }
    }

    do {
        printf("\nMenu escuela:\n");
        printf("1. Nota media de un curso\n");
        printf("2. Aprobados y suspensos (>= 5 aprobado) en asignatura y curso\n");
        printf("0. Salir del ejercicio 7\n");
        printf("Opcion: ");
        fflush(stdout);
        opcion = leer_entero();

        if (opcion == 1) {
            do {
                printf("Curso (1 a 3): ");
                fflush(stdout);
                curso = leer_entero();
            } while (curso < 1 || curso > 3);

            suma = 0.0;
            for (alumno = 0; alumno < 5; alumno++) {
                for (asig = 0; asig < 2; asig++) {
                    suma += notas[curso - 1][alumno][asig];
                }
            }
            printf("Nota media del curso %d: %.2f\n", curso, suma / 10.0);
        } else if (opcion == 2) {
            do {
                printf("Curso (1 a 3): ");
                fflush(stdout);
                curso = leer_entero();
            } while (curso < 1 || curso > 3);

            do {
                printf("Asignatura (1 a 2): ");
                fflush(stdout);
                asig = leer_entero();
            } while (asig < 1 || asig > 2);

            aprobados = 0;
            suspensos = 0;
            for (alumno = 0; alumno < 5; alumno++) {
                if (notas[curso - 1][alumno][asig - 1] >= 5.0) {
                    aprobados++;
                } else {
                    suspensos++;
                }
            }
            printf("Curso %d, Asignatura %d -> Aprobados: %d | Suspensos: %d\n",
                   curso, asig, aprobados, suspensos);
        }
    } while (opcion != 0);
}

//-------------------- EJERCICIO 8 ------------------------//

int es_primo_simple(int n) {
    int d;
    if (n <= 1) {
        return 0;
    }
    for (d = 2; d * d <= n; d++) {
        if (n % d == 0) {
            return 0;
        }
    }
    return 1;
}

void ejercicio_8(void) {
    int mat[3][3] = {
        {2, 4, 7},
        {9, 11, 15},
        {17, 18, 19}
    };
    int vec[6] = {1, 3, 5, 8, 13, 20};
    int f, c, i, primos_mat = 0, primos_vec = 0;

    printf("\n[EJERCICIO 8] Cantidad de numeros primos en matriz y vector\n");
    for (f = 0; f < 3; f++) {
        for (c = 0; c < 3; c++) {
            if (es_primo_simple(mat[f][c])) {
                primos_mat++;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (es_primo_simple(vec[i])) {
            primos_vec++;
        }
    }

    printf("Primos en matriz: %d | Primos en vector: %d | Total: %d\n",
           primos_mat, primos_vec, primos_mat + primos_vec);
}

//-------------------- EJERCICIO 9 ------------------------//

void ejercicio_9(void) {
    int mat[20][20];
    int i, j, suma = 0;

    printf("\n[EJERCICIO 9] Matriz 20x20 y suma de sus dos diagonales\n");
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            printf("mat[%d][%d]: ", i, j);
            fflush(stdout);
            mat[i][j] = leer_entero();
        }
    }

    for (i = 0; i < 20; i++) {
        if (i == (20 - 1 - i)) {
            suma += mat[i][i];
        } else {
            suma += mat[i][i] + mat[i][20 - 1 - i];
        }
    }

    printf("Suma de ambas diagonales: %d\n", suma);
}

//-------------------- EJERCICIO 10 ------------------------//

void ejercicio_10(void) {
    int pares[20];
    int i;

    printf("\n[EJERCICIO 10] 20 primeros numeros pares en grupos de 5\n");
    for (i = 0; i < 20; i++) {
        pares[i] = (i + 1) * 2;
    }

    for (i = 0; i < 20; i++) {
        printf("%4d", pares[i]);
        if ((i + 1) % 5 == 0) {
            printf("\n");
        }
    }
}

//-------------------- EJERCICIO 11 ------------------------//

void ejercicio_11(void) {
    int numeros[30];
    int i, pos = 0, neg = 0, ceros = 0;

    printf("\n[EJERCICIO 11] Contar positivos, negativos y ceros en 30 numeros\n");
    for (i = 0; i < 30; i++) {
        printf("Numero %d: ", i + 1);
        fflush(stdout);
        numeros[i] = leer_entero();
        if (numeros[i] > 0) {
            pos++;
        } else if (numeros[i] < 0) {
            neg++;
        } else {
            ceros++;
        }
    }

    printf("Positivos: %d | Negativos: %d | Ceros: %d\n", pos, neg, ceros);
}

//-------------------- EJERCICIO 12 ------------------------//

void ejercicio_12(void) {
    double numeros[20];
    double max_val;
    int i, max_idx = 0;

    printf("\n[EJERCICIO 12] Maximo de 20 numeros reales (menor indice si repite)\n");
    for (i = 0; i < 20; i++) {
        printf("Real %d: ", i + 1);
        fflush(stdout);
        numeros[i] = leer_real();
    }

    max_val = numeros[0];
    max_idx = 0;
    for (i = 1; i < 20; i++) {
        if (numeros[i] > max_val) {
            max_val = numeros[i];
            max_idx = i;
        }
    }

    printf("Valor maximo: %.2f en el indice %d\n", max_val, max_idx);
}

//-------------------- EJERCICIO 13 ------------------------//

void ejercicio_13(void) {
    int arr[10];
    int i;
    long long cuad, cubo;

    printf("\n[EJERCICIO 13] 10 numeros con su cuadrado y cubo\n");
    for (i = 0; i < 10; i++) {
        printf("Entero %d: ", i + 1);
        fflush(stdout);
        arr[i] = leer_entero();
    }

    for (i = 0; i < 10; i++) {
        cuad = (long long)arr[i] * (long long)arr[i];
        cubo = cuad * (long long)arr[i];
        printf("Valor: %d | Cuadrado: %lld | Cubo: %lld\n", arr[i], cuad, cubo);
    }
}

//-------------------- EJERCICIO 14 ------------------------//

void ejercicio_14(void) {
    int matriz[10][10];
    int f, c, suma_f, suma_c;

    printf("\n[EJERCICIO 14] Matriz 10x10: elementos y suma por fila y columna\n");
    for (f = 0; f < 10; f++) {
        for (c = 0; c < 10; c++) {
            printf("matriz[%d][%d]: ", f, c);
            fflush(stdout);
            matriz[f][c] = leer_entero();
        }
    }

    for (f = 0; f < 10; f++) {
        suma_f = 0;
        printf("Fila %d: ", f);
        for (c = 0; c < 10; c++) {
            printf("%d ", matriz[f][c]);
            suma_f += matriz[f][c];
        }
        printf("-> Suma fila: %d\n", suma_f);
    }

    for (c = 0; c < 10; c++) {
        suma_c = 0;
        printf("Columna %d: ", c);
        for (f = 0; f < 10; f++) {
            printf("%d ", matriz[f][c]);
            suma_c += matriz[f][c];
        }
        printf("-> Suma col: %d\n", suma_c);
    }
}

//-------------------- EJERCICIO 15 ------------------------//

void copiarArray(const int origen[], int destino[], int tam) {
    int i;
    for (i = 0; i < tam; i++) {
        destino[i] = origen[i];
    }
}

void ejercicio_15(void) {
    int a[5] = {11, 22, 33, 44, 55};
    int b[5];
    int i;

    printf("\n[EJERCICIO 15] Funcion copiarArray\n");
    copiarArray(a, b, 5);
    printf("Array copiado: ");
    for (i = 0; i < 5; i++) {
        printf("%d ", b[i]);
    }
    printf("\n");
}

//-------------------- EJERCICIO 16 ------------------------//

void paresImpares(void) {
    int arr[100];
    int temp[100];
    int i, idx = 0;

    printf("\n[EJERCICIO 16] paresImpares (100 aleatorios del 1 al 1000)\n");
    for (i = 0; i < 100; i++) {
        arr[i] = (rand() % 1000) + 1;
    }

    printf("Array original:\n");
    for (i = 0; i < 100; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    for (i = 0; i < 100; i++) {
        if (arr[i] % 2 == 0) {
            temp[idx++] = arr[i];
        }
    }
    for (i = 0; i < 100; i++) {
        if (arr[i] % 2 != 0) {
            temp[idx++] = arr[i];
        }
    }
    for (i = 0; i < 100; i++) {
        arr[i] = temp[i];
    }

    printf("Array reagrupado (pares e impares juntos):\n");
    for (i = 0; i < 100; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void ejercicio_16(void) {
    paresImpares();
}

//-------------------- EJERCICIO 17 ------------------------//

void vendedores(void) {
    double ingresos[18][10];
    int v, p, opcion;
    double monto, total_v, total_global;

    for (v = 0; v < 18; v++) {
        for (p = 0; p < 10; p++) {
            ingresos[v][p] = 0.0;
        }
    }

    do {
        printf("\nMenu vendedores (18x10):\n");
        printf("1. Almacenar ingreso\n");
        printf("2. Revisar total de cada vendedor\n");
        printf("3. Obtener ingresos totales\n");
        printf("0. Salir del ejercicio 17\n");
        printf("Opcion: ");
        fflush(stdout);
        opcion = leer_entero();

        if (opcion == 1) {
            do {
                printf("Vendedor (1 a 18): ");
                fflush(stdout);
                v = leer_entero();
            } while (v < 1 || v > 18);

            do {
                printf("Producto (1 a 10): ");
                fflush(stdout);
                p = leer_entero();
            } while (p < 1 || p > 10);

            printf("Monto de ingreso: ");
            fflush(stdout);
            monto = leer_real();
            ingresos[v - 1][p - 1] += monto;
        } else if (opcion == 2) {
            for (v = 0; v < 18; v++) {
                total_v = 0.0;
                for (p = 0; p < 10; p++) {
                    total_v += ingresos[v][p];
                }
                printf("Vendedor %2d -> Total: %.2f\n", v + 1, total_v);
            }
        } else if (opcion == 3) {
            total_global = 0.0;
            for (v = 0; v < 18; v++) {
                for (p = 0; p < 10; p++) {
                    total_global += ingresos[v][p];
                }
            }
            printf("Ingresos totales de la empresa: %.2f\n", total_global);
        }
    } while (opcion != 0);
}

void ejercicio_17(void) {
    printf("\n[EJERCICIO 17] Gestion de vendedores\n");
    vendedores();
}

//-------------------- EJERCICIO 18 ------------------------//

void ejercicio_18(void) {
    int asientos[25][4];
    int f, c, opcion;

    for (f = 0; f < 25; f++) {
        for (c = 0; c < 4; c++) {
            asientos[f][c] = 0;
        }
    }

    printf("\n[EJERCICIO 18] Reserva de asientos de cine (25x4)\n");
    do {
        printf("\nMenu cine:\n");
        printf("1. Reservar asiento\n");
        printf("2. Cancelar reserva\n");
        printf("3. Mostrar asientos (L = Libre, X = Ocupado)\n");
        printf("0. Salir del ejercicio 18\n");
        printf("Opcion: ");
        fflush(stdout);
        opcion = leer_entero();

        if (opcion == 1 || opcion == 2) {
            do {
                printf("Fila (1 a 25): ");
                fflush(stdout);
                f = leer_entero();
            } while (f < 1 || f > 25);

            do {
                printf("Columna (1 a 4): ");
                fflush(stdout);
                c = leer_entero();
            } while (c < 1 || c > 4);

            if (opcion == 1) {
                if (asientos[f - 1][c - 1] == 0) {
                    asientos[f - 1][c - 1] = 1;
                    printf("Asiento (%d, %d) reservado.\n", f, c);
                } else {
                    printf("Asiento ya ocupado.\n");
                }
            } else {
                if (asientos[f - 1][c - 1] == 1) {
                    asientos[f - 1][c - 1] = 0;
                    printf("Reserva cancelada en (%d, %d).\n", f, c);
                } else {
                    printf("El asiento ya estaba libre.\n");
                }
            }
        } else if (opcion == 3) {
            for (f = 0; f < 25; f++) {
                printf("Fila %2d: ", f + 1);
                for (c = 0; c < 4; c++) {
                    printf("[%c] ", asientos[f][c] == 1 ? 'X' : 'L');
                }
                printf("\n");
            }
        }
    } while (opcion != 0);
}

//-------------------- EJERCICIO 19 ------------------------//

void ejercicio_19(void) {
    char letras[50];
    int conteo[26];
    int i;

    for (i = 0; i < 26; i++) {
        conteo[i] = 0;
    }

    printf("\n[EJERCICIO 19] Contar letras mayusculas aleatorias (50)\n");
    for (i = 0; i < 50; i++) {
        letras[i] = (char)('A' + (rand() % 26));
        conteo[letras[i] - 'A']++;
        printf("%c ", letras[i]);
    }
    printf("\n");

    for (i = 0; i < 26; i++) {
        if (conteo[i] > 0) {
            printf("%c: %d\n", (char)('A' + i), conteo[i]);
        }
    }
}

//------------------------------FUNCION PRINCIPAL----------------------------//

int main(void) {
    srand((int)time(NULL));

    printf("=== GUIA DE EJERCICIOS DE MATRICES EN C ===\n");

    ejercicio_1();
    ejercicio_2();
    ejercicio_3();
    ejercicio_4();
    ejercicio_5();
    ejercicio_6();
    ejercicio_7();
    ejercicio_8();
    ejercicio_9();
    ejercicio_10();
    ejercicio_11();
    ejercicio_12();
    ejercicio_13();
    ejercicio_14();
    ejercicio_15();
    ejercicio_16();
    ejercicio_17();
    ejercicio_18();
    ejercicio_19();

    printf("\n=== TODOS LOS EJERCICIOS FINALIZADOS ===\n");
    return 0;
}