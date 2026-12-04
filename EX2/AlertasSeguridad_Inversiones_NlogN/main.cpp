#include <iostream>
#include <iomanip>
#include <climits>
using namespace std;


void contarInversiones(int * arr, int ini, int med, int fin, int &cant) {
    int lizq = med - ini + 1;
    int lder = fin - med;

    int izq[lizq+1];
    int der[lder+1];

    for (int i = ini; i <= med; i++)
        izq[i-ini] = arr[i];
    izq[lizq] = INT_MAX;

    for (int i = med+1; i <= fin; i++)
        der[i-med-1] = arr[i];
    der[lder] = INT_MAX;

    int p=0, q=0;
    for (int i = ini; i <= fin; i++) {
        if (izq[p] <= der[q]) {
            arr[i] = izq[p];
            p++;
        } else {
            for (int j = p; j < lizq; j++) cout << "(" << izq[j] << "," << der[q] << ") ";
            cant += lizq - p;
            arr[i] = der[q];
            q++;
        }
    }
}

void determinarInversiones(int * arr, int ini, int fin, int &cant) {
    if (ini == fin) return;
    int med = (ini + fin) / 2;
    //determinarInversiones(arr, med + 1, fin, cant);
    determinarInversiones(arr, ini, med, cant);
    determinarInversiones(arr, med + 1, fin, cant);
    contarInversiones(arr, ini, med, fin, cant);
}


int main() {
    int alertas[] = {4,4,3,2,1,1};
    int n = sizeof(alertas)/sizeof(alertas[0]);
    int cant = 0;
    determinarInversiones(alertas, 0, n-1, cant);
    cout << endl << "Cantidad de inversiones: " << cant << endl;
    return 0;
}
