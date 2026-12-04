#include <iostream>
#include <iomanip>
using namespace std;


int encontrarInicioZonaCaries(int * arr, int ini, int fin, int T) {
    if (ini==fin) {
        if (arr[ini]>T) return -1;
        else return ini;
    }
    int med = (ini+fin)/2;

    if (arr[med]>T) return encontrarInicioZonaCaries(arr, med+1, fin, T);
    else return encontrarInicioZonaCaries(arr, ini, med, T);
}

void imprimir(int pos, int * arr) {
    if (pos!=-1) {
        cout << "Primera zona con caries clínica detectada en la posición: "<< pos << endl;
        cout << "Densidad Registrada: " << arr[pos] << endl;
    } else cout << "No se detecta caries clínica." << endl;
}

int main() {
    int arr[] = {98,95,93,90,72,60,55,50};
    int n = sizeof(arr)/sizeof(arr[0]);
    int T = 80;

    int pos = encontrarInicioZonaCaries(arr, 0, n-1, T);
    imprimir(pos, arr);
    cout << endl;

    int arr2[] = {98, 95, 93, 90, 72, 60, 55, 50};
    n = sizeof(arr2)/sizeof(arr2[0]);
    T = 40;

    pos = encontrarInicioZonaCaries(arr2, 0, n-1, T);
    imprimir(pos, arr2);

    return 0;
}
