#include <stdio.h>
#include <stdlib.h>
#include <time.h> 
#include <string.h>

int mapLetterToInt(char letter){
    //convert the letter tu upercase
    int ascii;
    ascii = (int)letter;
    if(ascii >= 32 && ascii <= 126){
        ascii = ascii - 32;
    }else{
        exit(1);
    }
    //use the code ascii to map the letter
    return ascii;
}

char intToLetter(int index){
    return (char)(index + 32);
}

int * mapMessage(char *message){
    int length = 0;
    while(message[length] != '\0'){
        length++;
    }
    int *mappedMessage = (int *)malloc(length * sizeof(int));
    for(int i = 0; i < length; i++){
        if(((int)message[i] >= 32 && (int)message[i] <= 126)){
           int index = mapLetterToInt(message[i]);
           mappedMessage[i]=index;
        }
    }
    return mappedMessage;
}

int * affineCipherMessage(int *mappedMessage, int a, int b, int length, int n){
    int *cipheredMessage = (int *)malloc(length * sizeof(int));
    for(int i = 0; i < length; i++){
        cipheredMessage[i] = ( (long long)a * mappedMessage[i] + b ) % n;
    }
    return cipheredMessage;
}

int * desipherMessage(int *cipheredMessage, int a_inv, int b, int length, int n){
    int *decipheredMessage = (int *)malloc(length * sizeof(int));
    for(int i = 0; i < length; i++){
        decipheredMessage[i] = ( (long long)a_inv * (cipheredMessage[i] - b + n) ) % n;
    }
    return decipheredMessage;
}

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

int inverseMultiplicative(int a, int *coprimeArray, int n){
    for(int i = 0; i < n; i++){
        if((a * coprimeArray[i]) % n == 1){
            return coprimeArray[i];
        }
    }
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

    
    int randomIndexA = rand() % coprimeCount;
    int a = coprimeArray[randomIndexA];
    
    
    int b = rand() % n;

    printf("\nClave aleatoria generada para el cifrado afín:\n");
    printf("a = %d \n", a);
    printf("b = %d \n", b);

    printf("\nIngrese un mensaje a cifrar (caracteres ASCII del 32 al 126): ");
    char message[256];
    scanf(" %[^\n]s", message);
    int *mappedMessage = mapMessage(message);

    int length = strlen(message);
    int *cipheredMessage = affineCipherMessage(mappedMessage, a, b, length, n);

    char messageCiphered[256];
    for (int i = 0; i < length; i++) {
        messageCiphered[i] = intToLetter(cipheredMessage[i]);
        printf("%d ", cipheredMessage[i]);
    }
    messageCiphered[length] = '\0'; // Null-terminate the string
    printf("\nMensaje cifrado: %s\n", messageCiphered);
    
    int a_inv = inverseMultiplicative(a, coprimeArray, n);
    int *decipheredMessage = desipherMessage(cipheredMessage, a_inv, b, length, n);

    char messageDesiphered[256];
    for (int i = 0; i < length; i++) {
        messageDesiphered[i] = intToLetter(decipheredMessage[i]);
    }
    messageDesiphered[length] = '\0'; // Null-terminate the string
    printf("\nMensaje descifrado: %s\n", messageDesiphered);


    free(decipheredMessage);
    free(mappedMessage);
    free(coprimeArray);
    coprimeArray = NULL;

    return 0;
}