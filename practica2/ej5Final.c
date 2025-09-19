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
    FILE *archivo;
    int n, a, b, option;
    char message[256];
    int *coprimeArray = NULL;
    int coprimeCount = 0;

    srand(time(NULL));

    printf("Ingrese el tamano del alfabeto (n >= 2): ");
    scanf("%d", &n);
    
    // Generar la lista de coprimos una vez
    coprimeArray = generateCoprimeArray(n, &coprimeCount);
    if (coprimeArray == NULL || coprimeCount == 0) {
        printf("Error: No se pudo generar la lista de coprimos o no se encontraron\n");
        return 1;
    }
    
    //generar la lista de coprimos en un txt
    archivo = fopen("coprimos.txt", "w");
    if (archivo == NULL) {
        printf("Error al abrir el archivo.\n");
        return 1;
    }
    printf("Numeros coprimos con %d (Z_n*) son:\n", n);

    for (int i = 0; i < coprimeCount; i++) {
        printf("%d ", coprimeArray[i]);
        fprintf(archivo, "%d --- a-1= %d\n", coprimeArray[i], inverseMultiplicative(coprimeArray[i], coprimeArray, n));
    }


    do {
        printf("\n--- MENU DE OPCIONES ---\n");
        printf("1. Cifrar un mensaje\n");
        printf("2. Descifrar un mensaje\n");
        printf("3. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &option);
        getchar(); // Limpiar el buffer del teclado

        switch (option) {
            case 1: { // Cifrar
                int randomIndexA = rand() % coprimeCount;
                int a = coprimeArray[randomIndexA];
                int b = rand() % n;

                printf("Llave generada de forma aleatoria K(%d, %d) \n", a, b);

                printf("\nIngrese un mensaje a cifrar: ");
                scanf(" %[^\n]s", message);
                int length = strlen(message);
                int *mappedMessage = mapMessage(message);
                if (mappedMessage == NULL) break;
                
                int *cipheredMessage = affineCipherMessage(mappedMessage, a, b, length, n);
                if (cipheredMessage == NULL) break;

                char messageCiphered[256];
                for (int i = 0; i < length; i++) {
                    if (mappedMessage[i] != -1) {
                        messageCiphered[i] = intToLetter(cipheredMessage[i]);
                    } else {
                        messageCiphered[i] = message[i]; // Mantener caracteres no-letras
                    }
                }
                messageCiphered[length] = '\0';
                printf("Mensaje cifrado: %s\n", messageCiphered);

                free(mappedMessage);
                free(cipheredMessage);
                break;
            }
            case 2: { // Descifrar
                printf("\nIngrese un mensaje a descifrar: ");
                scanf(" %[^\n]s", message);
                printf("inserta la a: ");
                scanf("%d", &a);
                printf("inserta la b: ");
                scanf("%d", &b);

                int length = strlen(message);
                int *mappedCipheredMessage = mapMessage(message);
                if (mappedCipheredMessage == NULL) break;

                int a_inv = inverseMultiplicative(a, coprimeArray, n);
                int *decipheredMessage = desipherMessage(mappedCipheredMessage, a_inv, b, length, n);
                if (decipheredMessage == NULL) {
                    printf("Error: No se pudo descifrar. Verifique la clave.\n");
                    free(mappedCipheredMessage);
                    break;
                }

                char messageDeciphered[256];
                for (int i = 0; i < length; i++) {
                    messageDeciphered[i] = intToLetter(decipheredMessage[i]);
                }
                messageDeciphered[length] = '\0';
                printf("Mensaje descifrado: %s\n", messageDeciphered);

                free(mappedCipheredMessage);
                free(decipheredMessage);
                break;
            }
            case 3: { // Salir
                printf("Saliendo del programa. ¡Hasta luego!\n");
                break;
            }
            default:
                printf("Opcion no valida. Por favor, intente de nuevo.\n");
        }
    } while (option != 4);

    free(coprimeArray);

    fclose(archivo);
    return 0;
}