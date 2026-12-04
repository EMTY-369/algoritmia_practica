#include <iostream>
#include <climits>
using namespace std;
#include "Satelite.hpp"

void indice(struct Satelite * arr, int ini, int med, int fin) {
    int lizq = med - ini + 1;
    int lder = fin - med;

    struct Satelite izq[lizq+1];
    struct Satelite der[lder+1];

    for (int i = ini; i <= med; i++) izq[i-ini] = arr[i];
    izq[lizq] ={'0', INT_MAX, INT_MAX};

    for (int i=med+1; i <= fin; i++) der[i-med-1] = arr[i];
    der[lder] ={'0', INT_MAX, INT_MAX};

    int p=0, q=0;
    for (int i = ini; i <= fin; i++) {
        if (izq[p].disRec<der[q].disRec) {
            arr[i] = izq[p++];
        } else {
            arr[i] = der[q++];
        }
    }
}

void ordenarPorDistancia(struct Satelite * arr, int ini, int fin) {
    if (ini == fin) return;
    int med = (ini + fin) / 2;

    ordenarPorDistancia(arr, ini, med);
    ordenarPorDistancia(arr, med + 1, fin);
    indice(arr, ini, med, fin);
}

void contar(struct Satelite * arr, int ini, int med, int fin, int *contador) {
    int lizq = med - ini + 1;
    int lder = fin - med;

    struct Satelite izq[lizq+1];
    struct Satelite der[lder+1];

    for (int i = ini; i <= med; i++) izq[i-ini] = arr[i];
    izq[lizq] ={'0', INT_MAX, INT_MAX};

    for (int i=med+1; i <= fin; i++) der[i-med-1] = arr[i];
    der[lder] ={'0', INT_MAX, INT_MAX};

    int p=0, q=0;
    for (int i = ini; i <= fin; i++) {
        if (izq[p].nivelDet<der[q].nivelDet) {
            arr[i] = izq[p];
            p++;
        } else {
            der[q].indPrio+=p;
            arr[i] = der[q];
            q++;
        }
    }
}

void contarIndice(struct Satelite * arr, int ini, int fin, int *contador) {
    if (ini == fin) return;
    int med = (ini + fin) / 2;
    contarIndice(arr, ini, med, contador);
    contarIndice(arr, med + 1, fin, contador);
    contar(arr, ini, med, fin, contador);
}

void determinarIndPrio(struct Satelite *arr, int n, int *contador) {
    ordenarPorDistancia(arr, 0, n-1);
    for (int i=0; i<n; i++) contador[i]=0;
    contarIndice(arr, 0, n-1, contador);
}

int main() {
    struct Satelite satelites[] = {
        {'A',1,1,0},
        {'B',3,3,0},
        {'C', 2, 4,0},
        {'D', 4, 5,0},
        {'E', 5, 2,0},
    };

    int n=sizeof(satelites)/sizeof(satelites[0]);

    int contador[n];
    determinarIndPrio(satelites, n, contador);

    for (int i=0; i<n; i++) {
        cout << satelites[i].identificador<< " " << satelites[i].indPrio << endl;
    }

    return 0;
}
