#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void limpiar_entrada_std(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

//-------------------- EJERCICIO 1 ------------------------//

long long factorial_rec(int n) {
    if (n <= 1) {
        return 1LL;
    }
    return (long long)n * factorial_rec(n - 1);
}

void ejercicio_1(void) {
    int n;
    printf("\n[EJERCICIO 1] Factorial de un numero\n");
    do {
        printf("Ingrese un numero entero (>= 0): ");
        fflush(stdout);
        if (scanf("%d", &n) != 1) {
            limpiar_entrada_std();
            n = -1;
        } else {
            limpiar_entrada_std();
        }
    } while (n < 0);

    printf("Factorial de %d = %lld\n", n, factorial_rec(n));
}

//-------------------- EJERCICIO 2 ------------------------//

long long fibonacci_rec(int n) {
    if (n <= 0) {
        return 0LL;
    }
    if (n == 1) {
        return 1LL;
    }
    return fibonacci_rec(n - 1) + fibonacci_rec(n - 2);
}

void ejercicio_2(void) {
    int n;
    printf("\n[EJERCICIO 2] Serie de Fibonacci\n");
    do {
        printf("Ingrese el termino n (>= 0): ");
        fflush(stdout);
        if (scanf("%d", &n) != 1) {
            limpiar_entrada_std();
            n = -1;
        } else {
            limpiar_entrada_std();
        }
    } while (n < 0);

    printf("Fibonacci(%d) = %lld\n", n, fibonacci_rec(n));
}

//-------------------- EJERCICIO 3 ------------------------//

int suma_digitos_rec(int n) {
    if (n == 0) {
        return 0;
    }
    return (n % 10) + suma_digitos_rec(n / 10);
}

void ejercicio_3(void) {
    int n;
    printf("\n[EJERCICIO 3] Suma de digitos\n");
    do {
        printf("Ingrese un numero entero positivo: ");
        fflush(stdout);
        if (scanf("%d", &n) != 1) {
            limpiar_entrada_std();
            n = -1;
        } else {
            limpiar_entrada_std();
        }
    } while (n < 0);

    printf("Suma de digitos de %d = %d\n", n, suma_digitos_rec(n));
}

//-------------------- EJERCICIO 4 ------------------------//

void invertir_cadena_rec(char *cad, int inicio, int fin) {
    char temp;
    if (inicio >= fin) {
        return;
    }
    temp = cad[inicio];
    cad[inicio] = cad[fin];
    cad[fin] = temp;
    invertir_cadena_rec(cad, inicio + 1, fin - 1);
}

void ejercicio_4(void) {
    char cadena[100];
    printf("\n[EJERCICIO 4] Inversion de una cadena\n");
    printf("Ingrese una palabra o frase corta: ");
    fflush(stdout);
    if (fgets(cadena, 100, stdin) != NULL) {
        cadena[strcspn(cadena, "\r\n")] = '\0';
        printf("Original : %s\n", cadena);
        invertir_cadena_rec(cadena, 0, (int)strlen(cadena) - 1);
        printf("Invertida: %s\n", cadena);
    }
}

//-------------------- EJERCICIO 5 ------------------------//

int contar_elementos_rec(const int arr[], int tam) {
    if (tam <= 0) {
        return 0;
    }
    return 1 + contar_elementos_rec(arr, tam - 1);
}

void ejercicio_5(void) {
    int arreglo[6] = {10, 20, 30, 40, 50, 60};
    int tam = 6;

    printf("\n[EJERCICIO 5] Conteo de elementos en un arreglo\n");
    printf("Arreglo: {10, 20, 30, 40, 50, 60}\n");
    printf("Total de elementos contados recursivamente: %d\n", contar_elementos_rec(arreglo, tam));
}

//-------------------- EJERCICIO 6 ------------------------//

double evaluar_expresion_rec(const char *expr, int inicio, int fin) {
    int i;
    char numero[64];
    int len;
    double divisor;

    while (inicio <= fin && expr[inicio] == ' ') {
        inicio++;
    }
    while (fin >= inicio && expr[fin] == ' ') {
        fin--;
    }

    for (i = fin; i >= inicio; i--) {
        if (expr[i] == '+' && i > inicio) {
            return evaluar_expresion_rec(expr, inicio, i - 1) +
                   evaluar_expresion_rec(expr, i + 1, fin);
        }
        if (expr[i] == '-' && i > inicio) {
            return evaluar_expresion_rec(expr, inicio, i - 1) -
                   evaluar_expresion_rec(expr, i + 1, fin);
        }
    }

    for (i = fin; i >= inicio; i--) {
        if (expr[i] == '*') {
            return evaluar_expresion_rec(expr, inicio, i - 1) *
                   evaluar_expresion_rec(expr, i + 1, fin);
        }
        if (expr[i] == '/') {
            divisor = evaluar_expresion_rec(expr, i + 1, fin);
            if (divisor == 0.0) {
                printf("Error: division entre cero.\n");
                return 0.0;
            }
            return evaluar_expresion_rec(expr, inicio, i - 1) / divisor;
        }
    }

    len = fin - inicio + 1;
    if (len <= 0 || len >= 63) {
        return 0.0;
    }
    strncpy(numero, expr + inicio, len);
    numero[len] = '\0';
    return atof(numero);
}

void ejercicio_6(void) {
    char expr[100];
    printf("\n[EJERCICIO 6] Evaluacion de expresiones aritmeticas\n");
    printf("Ingrese una expresion simple (ej. 3+2*4): ");
    fflush(stdout);
    if (fgets(expr, 100, stdin) != NULL) {
        expr[strcspn(expr, "\r\n")] = '\0';
        printf("Resultado de \"%s\" = %.2f\n", expr, evaluar_expresion_rec(expr, 0, (int)strlen(expr) - 1));
    }
}

//-------------------- EJERCICIO 7 ------------------------//

int busqueda_binaria_rec(const int arr[], int valor, int inicio, int fin) {
    int medio;
    if (inicio > fin) {
        return -1;
    }
    medio = inicio + (fin - inicio) / 2;

    if (arr[medio] == valor) {
        return medio;
    }
    if (valor < arr[medio]) {
        return busqueda_binaria_rec(arr, valor, inicio, medio - 1);
    }
    return busqueda_binaria_rec(arr, valor, medio + 1, fin);
}

void ejercicio_7(void) {
    int arr[10] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int tam = 10;
    int buscado, pos;

    printf("\n[EJERCICIO 7] Busqueda binaria recursiva\n");
    printf("Arreglo ordenado: {2, 5, 8, 12, 16, 23, 38, 56, 72, 91}\n");
    printf("Ingrese el numero a buscar: ");
    fflush(stdout);
    if (scanf("%d", &buscado) != 1) {
        limpiar_entrada_std();
        buscado = 0;
    } else {
        limpiar_entrada_std();
    }

    pos = busqueda_binaria_rec(arr, buscado, 0, tam - 1);
    if (pos != -1) {
        printf("Elemento encontrado en el indice: %d\n", pos);
    } else {
        printf("Elemento no encontrado (-1).\n");
    }
}

//-------------------- EJERCICIO 8 ------------------------//

int es_palindromo_rec(const char *cad, int inicio, int fin) {
    char c1, c2;
    if (inicio >= fin) {
        return 1;
    }
    c1 = cad[inicio];
    c2 = cad[fin];
    if (c1 >= 'A' && c1 <= 'Z') {
        c1 = (char)(c1 + ('a' - 'A'));
    }
    if (c2 >= 'A' && c2 <= 'Z') {
        c2 = (char)(c2 + ('a' - 'A'));
    }
    if (c1 != c2) {
        return 0;
    }
    return es_palindromo_rec(cad, inicio + 1, fin - 1);
}

void ejercicio_8(void) {
    char palabra[100];
    printf("\n[EJERCICIO 8] Verificacion de palindromos\n");
    printf("Ingrese una palabra (ej. reconocer, anilina): ");
    fflush(stdout);
    if (fgets(palabra, 100, stdin) != NULL) {
        palabra[strcspn(palabra, "\r\n")] = '\0';
        if (es_palindromo_rec(palabra, 0, (int)strlen(palabra) - 1)) {
            printf("\"%s\" ES un palindromo.\n", palabra);
        } else {
            printf("\"%s\" NO es un palindromo.\n", palabra);
        }
    }
}

//-------------------- EJERCICIO 9 ------------------------//

void combinaciones_binarias_rec(char *actual, int pos, int n) {
    if (pos == n) {
        actual[n] = '\0';
        printf("%s ", actual);
        return;
    }
    actual[pos] = '0';
    combinaciones_binarias_rec(actual, pos + 1, n);

    actual[pos] = '1';
    combinaciones_binarias_rec(actual, pos + 1, n);
}

void ejercicio_9(void) {
    int n;
    char actual[32];
    printf("\n[EJERCICIO 9] Generacion de combinaciones binarias\n");
    do {
        printf("Ingrese la longitud n (1 a 10): ");
        fflush(stdout);
        if (scanf("%d", &n) != 1) {
            limpiar_entrada_std();
            n = 0;
        } else {
            limpiar_entrada_std();
        }
    } while (n < 1 || n > 10);

    printf("Combinaciones de longitud %d:\n", n);
    combinaciones_binarias_rec(actual, 0, n);
    printf("\n");
}

//-------------------- EJERCICIO 10 ------------------------//

void hanoi_rec(int n, char origen, char auxiliar, char destino) {
    if (n == 1) {
        printf("Mover disco 1 de %c -> %c\n", origen, destino);
        return;
    }
    hanoi_rec(n - 1, origen, destino, auxiliar);
    printf("Mover disco %d de %c -> %c\n", n, origen, destino);
    hanoi_rec(n - 1, auxiliar, origen, destino);
}

void ejercicio_10(void) {
    int discos;
    printf("\n[EJERCICIO 10] Torres de Hanoi\n");
    do {
        printf("Ingrese el numero de discos (1 a 6): ");
        fflush(stdout);
        if (scanf("%d", &discos) != 1) {
            limpiar_entrada_std();
            discos = 0;
        } else {
            limpiar_entrada_std();
        }
    } while (discos < 1 || discos > 6);

    hanoi_rec(discos, 'A', 'B', 'C');
}

//-------------------- EJERCICIO 11 ------------------------//

int contar_vocales_rec(const char *cad) {
    char c;
    int es_vocal;
    if (*cad == '\0') {
        return 0;
    }
    c = *cad;
    if (c >= 'A' && c <= 'Z') {
        c = (char)(c + ('a' - 'A'));
    }
    es_vocal = (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
    return es_vocal + contar_vocales_rec(cad + 1);
}

void ejercicio_11(void) {
    char texto[100];
    printf("\n[EJERCICIO 11] Conteo de vocales en una cadena\n");
    printf("Ingrese una cadena de texto: ");
    fflush(stdout);
    if (fgets(texto, 100, stdin) != NULL) {
        texto[strcspn(texto, "\r\n")] = '\0';
        printf("Total de vocales: %d\n", contar_vocales_rec(texto));
    }
}

//-------------------- EJERCICIO 12 ------------------------//

void decimal_a_binario_rec(int n) {
    if (n > 1) {
        decimal_a_binario_rec(n / 2);
    }
    printf("%d", n % 2);
}

void ejercicio_12(void) {
    int n;
    printf("\n[EJERCICIO 12] Conversion decimal a binario\n");
    do {
        printf("Ingrese un numero entero (>= 0): ");
        fflush(stdout);
        if (scanf("%d", &n) != 1) {
            limpiar_entrada_std();
            n = -1;
        } else {
            limpiar_entrada_std();
        }
    } while (n < 0);

    printf("Binario de %d: ", n);
    decimal_a_binario_rec(n);
    printf("\n");
}

//-------------------- EJERCICIO 13 ------------------------//

int mcd_rec(int a, int b) {
    if (b == 0) {
        return a;
    }
    return mcd_rec(b, a % b);
}

void ejercicio_13(void) {
    int a, b;
    printf("\n[EJERCICIO 13] Maximo Comun Divisor (Euclides)\n");
    do {
        printf("Ingrese dos enteros positivos (a b): ");
        fflush(stdout);
        if (scanf("%d %d", &a, &b) != 2) {
            limpiar_entrada_std();
            a = -1;
            b = -1;
        } else {
            limpiar_entrada_std();
        }
    } while (a <= 0 || b <= 0);

    printf("MCD(%d, %d) = %d\n", a, b, mcd_rec(a, b));
}

//-------------------- EJERCICIO 14 ------------------------//

int es_primo_rec(int n, int divisor) {
    if (n <= 1) {
        return 0;
    }
    if (divisor * divisor > n) {
        return 1;
    }
    if (n % divisor == 0) {
        return 0;
    }
    return es_primo_rec(n, divisor + 1);
}

void ejercicio_14(void) {
    int n;
    printf("\n[EJERCICIO 14] Verificacion de numero primo\n");
    do {
        printf("Ingrese un entero positivo: ");
        fflush(stdout);
        if (scanf("%d", &n) != 1) {
            limpiar_entrada_std();
            n = -1;
        } else {
            limpiar_entrada_std();
        }
    } while (n < 1);

    if (es_primo_rec(n, 2)) {
        printf("%d ES un numero primo.\n", n);
    } else {
        printf("%d NO es un numero primo.\n", n);
    }
}

//-------------------- EJERCICIO 15 ------------------------//

int sumar_matriz_rec(int matriz[3][3], int filas, int cols, int f, int c) {
    if (f >= filas) {
        return 0;
    }
    if (c >= cols) {
        return sumar_matriz_rec(matriz, filas, cols, f + 1, 0);
    }
    return matriz[f][c] + sumar_matriz_rec(matriz, filas, cols, f, c + 1);
}

void ejercicio_15(void) {
    int matriz[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    printf("\n[EJERCICIO 15] Suma de elementos de una matriz\n");
    printf("Matriz 3x3 del 1 al 9 -> Suma total = %d\n", sumar_matriz_rec(matriz, 3, 3, 0, 0));
}

//-------------------- EJERCICIO 16 ------------------------//

int contar_ocurrencias_rec(const int arr[], int tam, int buscado) {
    int coincide;
    if (tam <= 0) {
        return 0;
    }
    coincide = (arr[tam - 1] == buscado) ? 1 : 0;
    return coincide + contar_ocurrencias_rec(arr, tam - 1, buscado);
}

void ejercicio_16(void) {
    int arr[8] = {4, 2, 7, 4, 9, 4, 1, 4};
    int tam = 8;
    int buscado;

    printf("\n[EJERCICIO 16] Conteo de ocurrencias en un arreglo\n");
    printf("Arreglo: {4, 2, 7, 4, 9, 4, 1, 4}\n");
    printf("Ingrese el numero a contar: ");
    fflush(stdout);
    if (scanf("%d", &buscado) != 1) {
        limpiar_entrada_std();
        buscado = 0;
    } else {
        limpiar_entrada_std();
    }

    printf("El numero %d aparece %d veces.\n", buscado, contar_ocurrencias_rec(arr, tam, buscado));
}

//-------------------- EJERCICIO 17 ------------------------//

int multiplicar_rec(int a, int b) {
    if (b == 0) {
        return 0;
    }
    if (b < 0) {
        return -multiplicar_rec(a, -b);
    }
    return a + multiplicar_rec(a, b - 1);
}

void ejercicio_17(void) {
    int a, b;
    printf("\n[EJERCICIO 17] Multiplicacion mediante sumas sucesivas\n");
    printf("Ingrese dos numeros enteros (a b): ");
    fflush(stdout);
    if (scanf("%d %d", &a, &b) != 2) {
        limpiar_entrada_std();
        a = 0;
        b = 0;
    } else {
        limpiar_entrada_std();
    }

    printf("%d x %d = %d\n", a, b, multiplicar_rec(a, b));
}

//-------------------- EJERCICIO 18 ------------------------//

void imprimir_inverso_rec(const int arr[], int tam) {
    if (tam <= 0) {
        return;
    }
    printf("%d ", arr[tam - 1]);
    imprimir_inverso_rec(arr, tam - 1);
}

void ejercicio_18(void) {
    int arr[5] = {1, 2, 3, 4, 5};
    int tam = 5;

    printf("\n[EJERCICIO 18] Impresion de arreglo en orden inverso\n");
    printf("Original: 1 2 3 4 5\n");
    printf("Inverso : ");
    imprimir_inverso_rec(arr, tam);
    printf("\n");
}

//-------------------- EJERCICIO 19 ------------------------//

double potencia_rec(int a, int b) {
    if (b == 0) {
        return 1.0;
    }
    if (b < 0) {
        return 1.0 / potencia_rec(a, -b);
    }
    return (double)a * potencia_rec(a, b - 1);
}

void ejercicio_19(void) {
    int base, exp;
    printf("\n[EJERCICIO 19] Calculo de potencia (a^b)\n");
    printf("Ingrese base y exponente (a b): ");
    fflush(stdout);
    if (scanf("%d %d", &base, &exp) != 2) {
        limpiar_entrada_std();
        base = 0;
        exp = 0;
    } else {
        limpiar_entrada_std();
    }

    printf("%d^%d = %.4f\n", base, exp, potencia_rec(base, exp));
}

//-------------------- EJERCICIO 20 ------------------------//

void eliminar_espacios_rec(const char *origen, char *destino) {
    if (*origen == '\0') {
        *destino = '\0';
        return;
    }
    if (*origen != ' ') {
        *destino = *origen;
        eliminar_espacios_rec(origen + 1, destino + 1);
    } else {
        eliminar_espacios_rec(origen + 1, destino);
    }
}

void ejercicio_20(void) {
    char entrada[100];
    char sin_espacios[100];

    printf("\n[EJERCICIO 20] Eliminacion de espacios en una cadena\n");
    printf("Ingrese una frase con espacios: ");
    fflush(stdout);
    if (fgets(entrada, 100, stdin) != NULL) {
        entrada[strcspn(entrada, "\r\n")] = '\0';
        eliminar_espacios_rec(entrada, sin_espacios);
        printf("Sin espacios: \"%s\"\n", sin_espacios);
    }
}

//------------------------------FUNCION PRINCIPAL----------------------------//

int main(void) {
    printf("=== GUIA COMPLETA DE EJERCICIOS DE RECURSIVIDAD ===\n");

    /*Dentro del documento de Ejercicios de Recursividad se encuentra
    un listado de 20 ejercicios en donde, dentro de este programa todos
    los ejercicios ya estan hechos, sin utilizar struct, sizeof u otras
    funciones que el profesor aun no ha dado*/

    /*Es necesario recalcar que ninguno de estos ejercicios esta validado
    solo sirven como una referencia por si el profesor llega a pedirlos en
    el parcial*/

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
    ejercicio_20();

    printf("\n=== TODOS LOS EJERCICIOS FINALIZADOS ===\n");
    return 0;
}