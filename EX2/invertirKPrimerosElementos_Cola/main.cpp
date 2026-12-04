#include "BibliotecaCola/funcionesCola.h"

void invertirRecursivo(struct Cola & cola, int k) {
    if (k==0) return;
    int num = desencolar(cola).numero;
    invertirRecursivo(cola, k - 1);
    encolar(cola, {num});
}

void inverterKPrimerosElementos(struct Cola &cola, int k) {
    if (k>cola.longitud) k = cola.longitud;
    if (k<=1) return;
    invertirRecursivo(cola, k);
    for (int i=k; i<cola.longitud; i++) {
        encolar(cola, {desencolar(cola).numero});
    }
}

int main() {
    struct Cola cola;
    construir(cola);
    encolar(cola,{1});
    encolar(cola,{2});
    encolar(cola,{3});
    encolar(cola,{4});
    encolar(cola,{5});

    inverterKPrimerosElementos(cola, 3);

    imprimir(cola);

    return 0;
}
