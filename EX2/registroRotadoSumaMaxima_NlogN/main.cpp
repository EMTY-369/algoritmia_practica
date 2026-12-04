#include <iostream>
#include <iomanip>
#include <climits>
using namespace std;
#define N 2

int encontrarPosRotado(int arr[][N], int ini, int fin) {
    if (ini == fin) return ini;
    int med = (ini + fin) / 2;
    if (arr[ini][0]<arr[med][0]) return encontrarPosRotado(arr, med, fin);
    else return encontrarPosRotado(arr, ini, med);
}

int cruceMaximo(int arr[][N], int ini, int med, int fin) {
    int suma = 0, maxizq=INT_MIN, maxder=INT_MIN;

    for (int i=med; i>=ini; i--) {
        suma += arr[i][1];
        if (suma > maxizq)
            maxizq = suma;
    }

    suma = 0;
    for (int i=med+1; i<=fin; i++) {
        suma += arr[i][1];
        if (suma > maxder)
            maxder = suma;
    }

    return max(maxizq+maxder, max(maxizq, maxder));
}

int calcularMaximaSuma(int arr[][N], int ini, int fin) {
    if (ini == fin) return arr[ini][1];
    int med = (ini + fin) / 2;
    int mizq = calcularMaximaSuma(arr, ini, med);
    int mder = calcularMaximaSuma(arr, med + 1, fin);
    int mmed = cruceMaximo(arr, ini, med, fin);

    return max(mmed, max(mizq, mder));
}

int main() {
    int A[][N] = {{50,4},{60,-1},{70,3},{80,-2},{10,-4},{20,5},{30,1},{40,-2}};
    int n = sizeof(A)/sizeof(A[0]);

    int pos = encontrarPosRotado(A,0,n-1) + 1;
    cout << "Posición inicial original: " << pos << endl;

    int A_desrotar[n][N];
    for (int i = 0; i < n; i++) {
        if (pos == n) pos = 0;
        A_desrotar[i][0] = A[pos][0];
        A_desrotar[i][1] = A[pos][1];
        pos ++;
    }

    for (int i = 0; i < n; i++) {
        cout << A_desrotar[i][0] << " ";
    }

    cout << endl << "Máxima acumulación de riesgo en un intervalo continuo: " << calcularMaximaSuma(A_desrotar, 0, n-1) << endl << endl;



    int B[][N] = {{80, -4}, {90, -2}, {10, 1}, {20, -3}, {30, 6}, {40, -8}, {50, 5}, {60, 2}, {70, -1}};
    n = sizeof(B)/sizeof(B[0]);

    pos = encontrarPosRotado(B,0,n-1) + 1;
    cout << "Posición inicial original: " << pos << endl;

    int B_desrotar[n][N];
    for (int i = 0; i < n; i++) {
        if (pos == n) pos = 0;
        B_desrotar[i][0] = B[pos][0];
        B_desrotar[i][1] = B[pos][1];
        pos ++;
    }

    for (int i = 0; i < n; i++) {
        cout << B_desrotar[i][0] << " ";
    }

    cout << endl << "Máxima acumulación de riesgo en un intervalo continuo: " << calcularMaximaSuma(B_desrotar, 0, n-1) << endl << endl;



    int C[][N] = {{40, 6}, {50, -4}, {60, -9}, {70, 0}, {80, 7}, {90, -1}, {100, 4}, {10, -3}, {20, 1}, {30, 4}};
    n = sizeof(C)/sizeof(C[0]);

    pos = encontrarPosRotado(C,0,n-1) + 1;
    cout << "Posición inicial original: " << pos << endl;

    int C_desrotar[n][N];
    for (int i = 0; i < n; i++) {
        if (pos == n) pos = 0;
        C_desrotar[i][0] = C[pos][0];
        C_desrotar[i][1] = C[pos][1];
        pos ++;
    }

    for (int i = 0; i < n; i++) {
        cout << C_desrotar[i][0] << " ";
    }

    cout << endl << "Máxima acumulación de riesgo en un intervalo continuo: " << calcularMaximaSuma(C_desrotar, 0, n-1) << endl<< endl;

    return 0;
}
