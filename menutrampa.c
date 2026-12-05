/*Nuestro profesor quiere tener entradas validadas y que no pueda
ingresar ningun valor que rompa el programa, para lidiar con esa
problematica desarrolle un menu (que funciona tanto en linux como
en windows) en donde solo puede escanear una variable y si esta no
es la que se esta pidiendo el programa no se mueve*/

/*Por ende, esta es una funcion que solo lee el primer caracter que
sea ingresada en una variable char, y se utiliza *destino como puntero
porque queremos modificar el valor de la variable original, no una copia*/

#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
    #include <conio.h>
#endif //bloque de validacion de Windows

void leer_un_caracter(char *destino) {
#ifdef _WIN32
    *destino = (char)_getch();
#else
    system("stty -icanon -echo min 1 time 0");
    int ch = getchar();
    system("stty icanon echo");
    *destino = (ch == EOF) ? '\0' : (char)ch;
#endif
}


//---------------------- FUNCION PRINCIPAL ----------------------//

int main () {

char opcion;

for(int i = 0; i < 10; i++) {

    printf("Ingrese una opcion (a, b, c): ");
    leer_un_caracter(&opcion);

    printf("La opcion ingresada es: %c\n", opcion);
}

return 0;

}