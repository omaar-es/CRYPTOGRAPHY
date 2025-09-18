#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>  

using namespace std;

vector<int> primeNum = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 37, 43, 47};

void mulTable(int n) {
    if(n < 2 || n > 50) {
        cout << "Invalid value.\n";
        return; 
    }    

    cout << "Multiplication table for Z_" << n  << ":\n" << "*\t";

    for(int x = 1; x < n; x++) {
        cout << x << "\t";
    }

    cout << "\n";

    for(int x = 1; x < n; x++) {
        cout << x << "\t";
        for(int y = 1; y < n; y++) {
            cout << (x * y) % n << "\t";
        }
        cout << "\n";
    }
}

// Select a random even number 
int selectEven() {
    int x;

    x = (rand() % 25) * 2 + 2;

    return x;
}

// Select a random odd number 
int selectOdd() {
    int x;

    x = (rand() % 25) * 2 + 1;

    return x;
}

int main() {
    int x = selectEven();
    int y = selectOdd();
    int z = primeNum.at(rand() % primeNum.size());

    mulTable(x);
    mulTable(y);
    mulTable(z);

    return 0;
}