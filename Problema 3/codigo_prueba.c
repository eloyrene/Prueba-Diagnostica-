/*
 * Programa de prueba en C
 * para el Problema 3 - UNEG 2025-II
 */
#include <stdio.h>
#include <stdlib.h>

/* Calcula el factorial de n de forma recursiva */
int factorial(int n) {
    if (n <= 0) return 1;
    return n * factorial(n - 1);
}

/* Verifica si un numero es primo */
int esPrimo(int n) {
    if (n < 2) return 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

int main(void) {
    int numero;
    float resultado;

    printf("Ingrese un numero: ");
    scanf("%d", &numero);

    /* Calcular factorial */
    long fact = factorial(numero);
    printf("Factorial de %d = %ld\n", numero, fact);

    /* Verificar si es primo */
    if (esPrimo(numero)) {
        printf("%d ES primo\n", numero);
    } else {
        printf("%d NO es primo\n", numero);
    }

    /* Tabla de factoriales */
    for (int i = 0; i <= numero; i++) {
        printf("  %d! = %ld\n", i, factorial(i));
    }

    /* Clasificacion del numero */
    switch (numero % 3) {
        case 0:
            printf("Divisible entre 3\n");
            break;
        case 1:
            printf("Residuo 1\n");
            break;
        default:
            printf("Residuo 2\n");
            break;
    }

    /* Suma con while */
    int suma = 0;
    int i = 1;
    while (i <= numero) {
        suma += i;
        i++;
    }

    /* do-while y modificadores */
    const int LIMITE = 100;
    typedef unsigned int uint;
    static int contador = 0;

    do {
        contador++;
    } while (contador < 3);

    return 0;
}
