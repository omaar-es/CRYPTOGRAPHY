#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> 

char* generateRandomAlphabet(int n) {
    char baseAlphabet[95];
    for (int i = 0; i < 95; i++) {
        baseAlphabet[i] = (char)(i + 32);
    }

    for (int i = 94; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = baseAlphabet[i];
        baseAlphabet[i] = baseAlphabet[j];
        baseAlphabet[j] = temp;
    }

    char* finalAlphabet = (char*)malloc((n + 1) * sizeof(char));
    for (int i = 0; i < n; i++) {
        finalAlphabet[i] = baseAlphabet[i];
    }
    finalAlphabet[n] = '\0'; // Terminar la cadena

    return finalAlphabet;
}


int mapCharToIntCustom(char letter, const char* alphabet, int n) {
    for (int i = 0; i < n; i++) {
        if (alphabet[i] == letter) {
            return i; 
        }
    }
    return -1; 
}

char intToCharCustom(int index, const char* alphabet) {
    return alphabet[index]; // Simplemente devuelve el carácter en esa posición.
}

int * encipherMessage(int *mappedMessage, int key, int length, int n){
    int *encipheredMessage = (int *)malloc(length * sizeof(int));
    for(int i = 0; i < length; i++){
        encipheredMessage[i] = (mappedMessage[i] + key) % n;
    }
    return encipheredMessage;
}

int *decipherMessage(int *encipheredMessage, int key, int length, int n){
    int *decipheredMessage = (int *)malloc(length * sizeof(int));
    for(int i = 0; i < length; i++){
        decipheredMessage[i] = (encipheredMessage[i] - (key % n) + n) % n;
    }
    return decipheredMessage;
}

int main() {
    // Inicializa el generador de números aleatorios
    srand(time(NULL));

    int n;
    printf("Introduce el tamano del abecedario (1 a 95): ");
    scanf("%d", &n);
    // Limpiar el buffer de entrada después de leer un número
    while (getchar() != '\n');

    if (n < 1 || n > 95) {
        printf("Error: El tamano debe estar entre 1 y 95.\n");
        return 1;
    }

    // 1. Generar y mostrar el alfabeto aleatorio
    char* customAlphabet = generateRandomAlphabet(n);
    printf("\nTu abecedario aleatorio es: %s\n", customAlphabet);
    printf("Escribe un mensaje usando solo los caracteres de este abecedario.\n");

    // 2. Pedir mensaje y llave al usuario
    char message[100];
    printf("\nIntroduce tu mensaje: ");
    scanf("%[^\n]s", message);

    int key;
    printf("Introduce una llave numerica: ");
    scanf("%d", &key);
    
    int length = strlen(message);

    // 3. Mapear el mensaje a enteros usando el nuevo alfabeto
    int* mapped = (int*)malloc(length * sizeof(int));
    for (int i = 0; i < length; i++) {
        mapped[i] = mapCharToIntCustom(message[i], customAlphabet, n);
        if (mapped[i] == -1) {
            printf("\nError: El caracter '%c' no se encuentra en el abecedario generado.\n", message[i]);
            free(mapped);
            free(customAlphabet);
            return 1;
        }
    }

    // 4. Cifrar el mensaje (ahora el módulo es 'n')
    int* enciphered = encipherMessage(mapped, key, length, n);

    printf("\nMensaje cifrado: ");
    for (int i = 0; i < length; i++) {
        printf("%c", intToCharCustom(enciphered[i], customAlphabet));
    }
    printf("\n");

    // 5. Descifrar el mensaje (ahora el módulo es 'n')
    int* deciphered = decipherMessage(enciphered, key, length, n);

    printf("Mensaje descifrado: ");
    for (int i = 0; i < length; i++) {
        printf("%c", intToCharCustom(deciphered[i], customAlphabet));
    }
    printf("\n");

    // 6. Liberar toda la memoria dinámica
    free(customAlphabet);
    free(mapped);
    free(enciphered);
    free(deciphered);

    return 0;
}

