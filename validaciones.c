#include <stdio.h>
#include <stdlib.h>

//----------------------FUNCION PARA LEER UN CARACTER------------------------//

#ifdef _WIN32
    #include <conio.h>
#endif

void iniciar_lectura_rapida(void) {
#ifndef _WIN32
    system("stty -icanon -echo min 1 time 0");
#endif
}

void restaurar_terminal(void) {
#ifndef _WIN32
    system("stty icanon echo");
#endif
}

int leer_un_caracter(void) {
#ifdef _WIN32
    return _getch();
#else
    return getchar();
#endif
}

//----------------------FUNCION PARA VALIDAR UN CARACTER---------------------//

void leer_caracter_valido(char *destino) {
    int ch;
    iniciar_lectura_rapida();
    while (1) {
        ch = leer_un_caracter();
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
            *destino = (char)ch;
            printf("%c\n", *destino);
            fflush(stdout);
            restaurar_terminal();
            return;
        }
    }
}

//----------------------FUNCION PARA VALIDAR UN ENTERO-----------------------//

void leer_entero_valido(int *destino) {
    int acumulado = 0;
    int signo = 1;
    int tiene_signo = 0;
    int tiene_digito = 0;
    int ch;

    iniciar_lectura_rapida();
    while (1) {
        ch = leer_un_caracter();

        if (ch == '\n' || ch == '\r') {
            if (tiene_digito) {
                *destino = acumulado * signo;
                printf("\n");
                fflush(stdout);
                restaurar_terminal();
                return;
            }
        } else if (ch == 8 || ch == 127) {
            if (tiene_digito) {
                acumulado /= 10;
                if (acumulado == 0) {
                    tiene_digito = 0;
                }
                printf("\b \b");
                fflush(stdout);
            } else if (tiene_signo) {
                signo = 1;
                tiene_signo = 0;
                printf("\b \b");
                fflush(stdout);
            }
        } else if (ch == '-' && !tiene_signo && !tiene_digito) {
            signo = -1;
            tiene_signo = 1;
            printf("-");
            fflush(stdout);
        } else if (ch >= '0' && ch <= '9') {
            int digito = ch - '0';
            if (acumulado <= (2147483647 - digito) / 10) {
                acumulado = acumulado * 10 + digito;
                tiene_digito = 1;
                printf("%c", ch);
                fflush(stdout);
            }
        }
    }
}

//----------------------FUNCION PARA VALIDAR UN DECIMAL-----------------------//

void leer_decimal_valido(double *destino) {
    double entera = 0.0;
    double fraccion = 0.0;
    double divisor = 1.0;
    double signo = 1.0;
    int tiene_signo = 0;
    int tiene_punto = 0;
    int tiene_digito = 0;
    int ch;

    iniciar_lectura_rapida();
    while (1) {
        ch = leer_un_caracter();

        if (ch == '\n' || ch == '\r') {
            if (tiene_digito) {
                *destino = signo * (entera + fraccion);
                printf("\n");
                fflush(stdout);
                restaurar_terminal();
                return;
            }
        } else if (ch == 8 || ch == 127) {
            if (tiene_punto && divisor > 1.0) {
                divisor /= 10.0;
                int ultimo = (int)(fraccion * divisor) % 10;
                fraccion = (fraccion * (divisor * 10.0) - ultimo) / (divisor * 10.0);
                printf("\b \b");
                fflush(stdout);
            } else if (tiene_punto && divisor == 1.0) {
                tiene_punto = 0;
                printf("\b \b");
                fflush(stdout);
            } else if (entera > 0.0) {
                entera = (double)((long)entera / 10);
                if (entera == 0.0) {
                    tiene_digito = 0;
                }
                printf("\b \b");
                fflush(stdout);
            } else if (tiene_digito) {
                tiene_digito = 0;
                printf("\b \b");
                fflush(stdout);
            } else if (tiene_signo) {
                signo = 1.0;
                tiene_signo = 0;
                printf("\b \b");
                fflush(stdout);
            }
        } else if (ch == '-' && !tiene_signo && !tiene_digito && !tiene_punto) {
            signo = -1.0;
            tiene_signo = 1;
            printf("-");
            fflush(stdout);
        } else if (ch == '.' && !tiene_punto) {
            tiene_punto = 1;
            printf(".");
            fflush(stdout);
        } else if (ch >= '0' && ch <= '9') {
            int digito = ch - '0';
            if (!tiene_punto) {
                entera = entera * 10.0 + (double)digito;
            } else {
                divisor *= 10.0;
                fraccion += (double)digito / divisor;
            }
            tiene_digito = 1;
            printf("%c", ch);
            fflush(stdout);
        }
    }
}

//------------------------------FUNCION PRINCIPAL----------------------------//

int main(void) {
    char letra;
    int entero;
    double decimal;

    printf("Caracter (a-z, A-Z): ");
    fflush(stdout);
    leer_caracter_valido(&letra);

    printf("Entero: ");
    fflush(stdout);
    leer_entero_valido(&entero);

    printf("Decimal: ");
    fflush(stdout);
    leer_decimal_valido(&decimal);

    printf("Guardados -> letra: %c | entero: %d | decimal: %.2f\n", letra, entero, decimal);

    return 0;
}