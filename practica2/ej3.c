#include <stdio.h>
#include <stdlib.h>
#include <time.h> 
#include <string.h>

int isCoprime(int m, int n) {
    int a, b, r;
    if (m > n) {
        a = m;
        b = n;
    } else {
        a = n;
        b = m;
    }
    while (b != 0) {
        r = a % b;
        a = b;
        b = r;
    }
    if (a == 1) {
        return 1;
    } else {
        return 0;
    }
}

int *generateCoprimeArray(int n, int *size) {
    int *coprimeArray = (int *)calloc(n, sizeof(int));
    if (coprimeArray == NULL) {
        return NULL; // Manejo de errores
    }
    int index = 0;
    for (int i = 1; i < n; i++) {
        if (isCoprime(i, n)) {
            coprimeArray[index] = i;
            index++;
        }
    }
    *size = index; 
    return coprimeArray;
}

int inverseMultiplicative(int a, int n) {
    for (int i = 1; i < n; i++) {
        if ((long long)a * i % n == 1) { 
            return i;
        }
    }
    return -1; 
}

int main() {
    int n;
    printf("Ingrese el tamano del alfabeto (n >= 2): ");
    scanf("%d", &n);

    // Inicializar el generador de números aleatorios
    srand(time(NULL));

    // Generar la lista de números coprimos (Z_n*)
    int coprimeCount = 0;
    int *coprimeArray = generateCoprimeArray(n, &coprimeCount);
    if (coprimeArray == NULL || coprimeCount == 0) {
        printf("Error: No se pudo generar la lista de coprimos o no se encontraron\n");
        return 1;
    }

    printf("Numeros coprimos con %d (Z_n*) son:\n", n);
    for (int i = 0; i < coprimeCount; i++) {
        printf("%d ", coprimeArray[i]);
    }
    printf("\n");

    // --- Generación de la clave (a, b) ---
    
    // 1. Elección de 'a' aleatoriamente
    int randomIndexA = rand() % coprimeCount;
    int a = coprimeArray[randomIndexA];
    
    // 2. Elección de 'b' aleatoriamente
    int b = rand() % n;

    printf("\nClave aleatoria generada para el cifrado afín:\n");
    printf("a = %d \n", a);
    printf("b = %d \n", b);

    // Liberar la memoria asignada dinámicamente
    free(coprimeArray);
    coprimeArray = NULL;

    return 0;
}