#include<stdio.h>
#include<stdlib.h>
#include <string.h>

int isCoprime(int m, int n){
    int a, b, r;
    if(m > n){
        a = m;
        b = n;
    }else{
        a = n;
        b = m;
    }
    r = a % b;
    while(r != 0){
        a = b;
        b = r;
        r = a % b;
    }
    if(b == 1){
        return 1;
    }else{
        return 0;
    }
}

int *generateCoprimeArray(int n){
    int *coprimeArray = (int *)calloc(n, sizeof(int));
    int index = 0;
    for(int i = 1; i < n; i++){
        if(isCoprime(i, n)){
            coprimeArray[index] = i;
            index++;
        }
    }
    return coprimeArray;
}

int inverseMultiplicative(int a, int *coprimeArray, int n){
    for(int i = 0; i < n; i++){
        if((a * coprimeArray[i]) % n == 1){
            return coprimeArray[i];
        }
    }
}

int main(){
    int n;
    printf("insert the size of alfabet: ");
    scanf("%d", &n);
    int *coprimeArray = generateCoprimeArray(n);
    printf("Coprime numbers with %d are:\n", n);
    for(int i = 0; i < n; i++){
        if(coprimeArray[i] != 0){
            printf("%d ", coprimeArray[i]);
        }
    }

    int a;
    printf("\ninsert a number from the coprime array to calculate its inverse multiplicative: ");
    scanf("%d", &a);
    int inverse = inverseMultiplicative(a, coprimeArray, n);
    printf("the inverse multiplicative of %d is: %d\n", a, inverse);   
    return 0;
}