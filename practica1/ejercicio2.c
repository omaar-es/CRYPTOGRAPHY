#include<stdio.h>
#include<stdlib.h>
#include <string.h>


int mapLetterToInt(char letter){
    //convert the letter tu upercase
    int ascii;
    ascii = (int)letter;
    if(letter >= 'a' && letter <= 'z'){
        ascii = ascii - 32;
    }
    //use the code ascii to map the letter
    return ascii - 65;
}

char intToLetter(int index){
    return (char)(index + 65);
}

int * mapMessage(char *message){
    int length = 0;
    while(message[length] != '\0'){
        length++;
    }
    int *mappedMessage = (int *)malloc(length * sizeof(int));
    for(int i = 0; i < length; i++){
        if((message[i] >= 'a' && message[i] <= 'z') || (message[i] >= 'A' && message[i] <= 'Z')){
           int index = mapLetterToInt(message[i]);
           mappedMessage[i]=index;
        }
    }
    return mappedMessage;
}

int * encipherMessage(int *mappedMessage, int key, int length){
    int *encipheredMessage = (int *)malloc(length * sizeof(int));
    for(int i = 0; i < length; i++){
        encipheredMessage[i] = (mappedMessage[i] + key) % 26;
    }
    return encipheredMessage;
}

int *decipherMessage(int *encipheredMessage, int key, int length){
    int *decipheredMessage = (int *)malloc(length * sizeof(int));
    for(int i = 0; i < length; i++){
        decipheredMessage[i] = (encipheredMessage[i] - key%26 +26) % 26;
    }
    return decipheredMessage;
}


int main(){
    int i = 0;
    int messageMap[100] = {0};    
    char message[100];
    char messageEnciphered[100];
    char messageDeciphered[100];

    printf("enter a message: ");
    scanf("%[^\n]s", message);

    int key;
    printf("\nenter a key: ");
    scanf("%d", &key);

    int *mapped = mapMessage(message);
    

    int length = strlen(message);
    for(int j = 0; j < length; j++){
        printf("%d ", mapped[j]);
    }
    int *enciphered = encipherMessage(mapped, key, length);
    printf("\nenciphered message: ");
    for(int j = 0; j < length; j++){
        // printf("%d ", enciphered[j]);
        messageEnciphered[j] = intToLetter(enciphered[j]);
        printf("%c ", messageEnciphered[j]);
    }

    int *deciphered = decipherMessage(enciphered, key, length);
    printf("\ndeciphered message: ");
    for(int j = 0; j < length; j++){
        messageDeciphered[j] = intToLetter(deciphered[j]);
        printf("%c ", messageDeciphered[j]);
    }

    free(deciphered);
    free(enciphered);
    free(mapped);


    return 0;
}