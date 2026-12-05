#include <stdio.h>

int main () {

/*Vale, ya se sabe que los punteros son una funcion dentro de C que
lo que hace es que almacenen la direccion de memoria de otra variable,
su uso normalmente es para manipular y acceder a los valores de las
 variables sin gastar muchos recursos */


                                //PUNTEROS CON INT

int valor = 10;
int *punteroint = &valor; /*El puntero almacena la direccion de memoria de la variable valor*/

printf("El valor de la variable es: %d\n", valor);
printf("La direccion de memoria de la variable es: %p\n", (void *)punteroint);
printf("El valor de la variable usando punteros es: %d\n", *punteroint); //A la hora de imprimir recordar usar *

                            //CONVERSIONES DE TIPO CAST

/*Si se ve en el codigo, en cierta parte pongo: (void *)punteroint, esto es
una conversion de tipo cast, y su estructura es algo asi> (tipo) valor*/
//Por ejemplo:

int ejemplo = 5;
(double) ejemplo; /*Con esto estamos haciendo que la variable entera ejemplo
pase a ser de tipo double*/

/*Cuando utilizamos la conversion de tipo cast con un puntero, es porque el
%p esta esperando una variable de tipo void y al hacer esa conversion estamos
evitando que existan problemas de sintaxis a la hora de imprimir o utilizar
una variable dentro del programa*/

                                //PUNTEROS CON CHAR

char letra = 'a';
char *punterochar = &letra;

printf("\nEl valor de a variable es: %c\n", letra);
printf("La direccion de memoria de la variable es: %p\n", (void *)punterochar);
printf("El valor de la variable usando punteros es: %c\n", *punterochar);

/*En dado caso que se quiera imprimir en pantalla una cadena de caracteres,
se utiliza el %s, en esta ocasion no lo utilice porque solo estoy citando
un caracter, pero, si fuera una cadea de caracteres se haria de esta forma*/

char cadena[] = "Hola mundo";
char *punterocadena = cadena;
printf("\nEl valor de la variable es: %s\n", cadena);
printf("La direccion de memoria de la variable es: %p\n", (void *)punterocadena);
printf("El valor de la variable usando punteros es: %s\n", punterocadena);

                                //PUNTEROS CON DOUBLE

double decimal = 3.14;
double *punterodouble = &decimal;
printf("\nEl valor de la variable es: %f\n", decimal);
printf("La direccion de memoria de la variable es: %p\n", (void *)punterodouble);
printf("El valor de la variable usando punteros es: %f\n", *punterodouble);

                                //PUNTEROS CON MATRICES

int matriz [3][3];
int a = 1;

printf("\nEl valor de la matriz es:\n\n");

/*Pequeña impresion de la funcion para saber a que estamos apuntando*/

for(int i = 0; i < 3; i++){
    printf("\t");
    for (int j = 0; j < 3; j++){
        matriz[i][j] = a++;
        printf("|%d|",matriz[i][j]);
            if(a==4 || a==7){
        printf("\n");
        }
    }

}

printf("\n");

/*Realmente el puntero funciona de la misma forma que una variable entera
solo que utilizando los mismos valores de una matriz*/

int *punteromatriz = &matriz[2][2]; /*Aqui estamos guardando la ubicacion de
donde se encuentra ubicada la variable en la memoria, pero al mismo tiempo
estamos guardando directamente el valor 9, de esta forma, en vez de que el 
compilador este buscando por la matriz uno por uno el valor hasta llegar a 9
con el puntero ahorramos memoria haciendo que directamente se apunte hacia el
valor deseado*/

printf("\nEl valor de la variable es: %d\n", matriz[2][2]);
printf("La direccion de memoria de la variable es: %p\n", (void *)punteromatriz);
printf("El valor de la variable usando punteros es: %d\n", *punteromatriz);

return 0;

}