#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaCola/funcionesCola.h"

void insertarIterativo(struct ABB &arbol, int valor) {
    NodoABB *actual = arbol.raiz;
    if (esArbolVacio(arbol)) plantarNodoArbolBinario(arbol.raiz,nullptr,{valor},nullptr);
    while (not esNodoVacio(actual)) {
        if (actual->elemento.numero > valor) {
            if (esNodoVacio(actual->izquierda)) {plantarNodoArbolBinario(actual->izquierda,nullptr,{valor},nullptr); return;}
            else actual = actual->izquierda;
        }
        else if (actual->elemento.numero < valor) {
            if (esNodoVacio(actual->derecha)) {plantarNodoArbolBinario(actual->derecha,nullptr,{valor},nullptr); return;}
            else actual = actual->derecha;
        }
        else {cout << "Valor ya insertado" << endl; return;}
    }
}

struct NodoABB * encontrarNodo(struct ABB &arbol, int numero) {
    NodoABB *actual = arbol.raiz;
    while (not esNodoVacio(actual)) {
        if (actual->elemento.numero > numero) actual = actual->izquierda;
        else if (actual->elemento.numero < numero) actual = actual->derecha;
        else break;
    }
    return actual;
}

void recorridoAmplitud(struct ABB &arbol) {
    struct Cola aux;
    construir(aux);

    encolar(aux, {arbol.raiz->elemento.numero});
    while (not esColaVacia(aux)) {
        struct NodoABB *actual = encontrarNodo(arbol, desencolar(aux).numero);
        if (not esNodoVacio(actual->izquierda)) encolar(aux, {actual->izquierda->elemento.numero});
        if (not esNodoVacio(actual->derecha)) encolar(aux, {actual->derecha->elemento.numero});
        imprimirNodo(actual);
    }
}

int main() {
    int valores[] = {50,30,70,20,40,60,80,10,25,35,45};
    int n = sizeof(valores)/sizeof(valores[0]);
    struct ABB arbol;
    construir(arbol);
    for(int i = 0; i < n; i++) {
        insertarIterativo(arbol, valores[i]);
    }

    recorridoAmplitud(arbol);

    return 0;
}
