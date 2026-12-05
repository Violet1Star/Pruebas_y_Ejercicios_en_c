#include <stdio.h>

/*El punto de la recursividad es que funciona como una funcion for,
es decir, se repite constantemente, sin embargo el for no puede
utilizarse fuera del main y la recursividad cumple esa mision
de ser una funcion que se repite constantemente pero puede estar
fuera del main. No solo cubriendo el labor del for, sino tambien
el del while, do-while y otras funciones recursivas que solo 
funcionan dentro del main

A continuacion, se muestran 3 funciones de variables que cubren
de manera externa la labor del for, while, do-while y que normalmente
cubren la mayoria de labores generales que llevan estas funciones...
aunque claramente dependiendo de lo que se pida estas funciones deben
ser alteradas porque no funcionan para todos los casos, sin embargo,
pueden utilizarse como referencia para desarrollar casos distintos*/

                                    //FOR

void recursividadfor(int i, int limite) {
    // 1. Caso base: detiene las llamadas
    if (i > limite) {
        return;
    }

    // Acción equivalente al cuerpo del for
    printf("%d ", i);  

    // 2. Paso recursivo: avanza el contador (equivale a i++)
    recursividadfor(i + 1, limite);
}


                                    //WHILE

void recursividadwhile(int i, int limite) {
    // 1. Caso base: detiene las llamadas
    if (i > limite) {
        return;
    }

    // Acción equivalente al cuerpo del while
    printf("%d ", i);  

    // 2. Paso recursivo: avanza el contador (equivale a i++)
    recursividadwhile(i + 1, limite);
}

                                    //DO-WHILE

void recursividaddowhile (int i, int limite) {
    // Acción equivalente al cuerpo del do-while
    printf("%d ", i);  

    // 1. Caso base: detiene las llamadas
    if (i >= limite) {
        return;
    }

    // 2. Paso recursivo: avanza el contador (equivale a i++)
    recursividaddowhile(i + 1, limite);
}

                                //FUNCION PRINCIPAL


int main () {

int limite = 10;

//Prueba1: utilizar el for hecho con una funcion recusiva
printf("Recursividad con for:\n");
recursividadfor(1, limite);

//Prueba2: utilizar el while hecho con una funcion recusiva
printf("\nRecursividad con while:\n");
recursividadwhile(1, limite);

//Prueba3: utilizar el do-while hecho con una funcion recusiva
printf("\nRecursividad con do-while:\n");
recursividaddowhile(1, limite);

return 0;

}






