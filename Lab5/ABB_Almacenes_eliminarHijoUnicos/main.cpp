#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaPila/funcionesPila.h"


void insertarIterativoABB(struct ABB &arbol, struct ElementoABB ele) {
    NodoABB *parArbol = arbol.raiz;
    if (esArbolVacio(arbol)) plantarNodoArbolBinario(arbol.raiz, nullptr, ele, nullptr);
    else {
        while (true) {
            if (parArbol->elemento.almacen>ele.almacen) {
                if (parArbol->izquierda!=nullptr)parArbol = parArbol->izquierda;
                else {
                    plantarNodoArbolBinario(parArbol->izquierda, nullptr, ele, nullptr);
                    break;
                };
            }
            else if (parArbol->elemento.almacen<ele.almacen) {
                if (parArbol->derecha!=nullptr) parArbol = parArbol->derecha;
                else {
                    plantarNodoArbolBinario(parArbol->derecha, nullptr, ele, nullptr);
                    break;
                }
            }
            else return;
        }
    }
}

void eliminarHijosUnicos(struct ABB &arbol) {
    Pila aux;
    construir(aux);
    NodoABB *pArbol = arbol.raiz, *ultimo = nullptr;

    while (pArbol != nullptr or not esPilaVacia(aux)) {
        if (pArbol!=nullptr) {
            apilar(aux,{pArbol});
            pArbol = pArbol->izquierda;
        } else {
            NodoABB *tope = cima(aux).nodo;
            if (tope->derecha!=nullptr and tope->derecha!=ultimo) {
                pArbol = tope->derecha;
            } else {
                ultimo = tope;
                NodoABB *evaluar = desapilar(aux).nodo;
                if (evaluar->derecha!=nullptr and evaluar->izquierda==nullptr) {
                    delete evaluar->derecha;
                    evaluar->derecha = nullptr;
                } else if (evaluar->derecha==nullptr and evaluar->izquierda!=nullptr) {
                    delete evaluar->izquierda;
                    evaluar->izquierda = nullptr;
                }
            }
        }
    }
}

int main() {
    struct ABB arbol;
    construir(arbol);

    insertarIterativoABB(arbol,{100});
    insertarIterativoABB(arbol,{50});
    insertarIterativoABB(arbol,{150});
    insertarIterativoABB(arbol,{25});
    insertarIterativoABB(arbol,{75});
    insertarIterativoABB(arbol,{125});
    insertarIterativoABB(arbol,{175});
    insertarIterativoABB(arbol,{30});
    insertarIterativoABB(arbol,{200});
    insertarIterativoABB(arbol,{28});
    insertarIterativoABB(arbol,{26});

    recorrerPostOrden(arbol);
    cout << endl;
    eliminarHijosUnicos(arbol);
    recorrerPostOrden(arbol);


    return 0;
}
