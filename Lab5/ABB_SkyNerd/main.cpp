#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"

void insertarAbbIterativo(ABB &arbol, ElementoABB ele) {
    NodoABB *pArbol = arbol.raiz;
    if (esArbolVacio(arbol)) plantarNodoArbolBinario(arbol.raiz, nullptr, ele, nullptr);
    else {
        while (pArbol != nullptr) {
            if (pArbol->elemento.idServidor < ele.idServidor) {
                if (pArbol->derecha!=nullptr) pArbol = pArbol->derecha;
                else {
                    plantarNodoArbolBinario(pArbol->derecha, nullptr, ele, nullptr);
                    break;
                }
            } else if (pArbol->elemento.idServidor > ele.idServidor) {
                if (pArbol->izquierda!=nullptr) pArbol = pArbol->izquierda;
                else {
                    plantarNodoArbolBinario(pArbol->izquierda, nullptr, ele, nullptr);
                    break;
                }
            } else return;

        }
    }

}

NodoABB * encontrarSkynerd(struct ABB &arbol) {
    NodoABB *pArbol = arbol.raiz, *encontrado = nullptr;

    while (pArbol != nullptr) {
        if (pArbol->izquierda==nullptr) {
            if (pArbol->elemento.flag == 'S' and encontrado == nullptr) encontrado = pArbol;
            pArbol = pArbol->derecha;
        } else {
            NodoABB *anterior = pArbol->izquierda;
            while (anterior->derecha!=nullptr and anterior->derecha!=pArbol)
                anterior = anterior->derecha;
            if (anterior->derecha==nullptr) {
                anterior->derecha = pArbol;
                pArbol = pArbol->izquierda;
            } else {
                anterior->derecha = nullptr;
                if (pArbol->elemento.flag == 'S' and encontrado == nullptr) encontrado = pArbol;
                pArbol = pArbol->derecha;
            }
        }
    }
    return encontrado;
}

void eliminarArbol(NodoABB *nodo_abb) {
    while (nodo_abb != nullptr) {
        if (nodo_abb->izquierda != nullptr) {
            NodoABB *hijo = nodo_abb->izquierda;
            nodo_abb->izquierda = hijo->derecha;
            hijo->derecha = nodo_abb;
            nodo_abb = hijo;
        } else {
            NodoABB *siguiente = nodo_abb->derecha;
            imprimirNodo(nodo_abb);
            delete nodo_abb;
            nodo_abb = siguiente;
        }
    }
}

void imprimirArbolPreOrden(struct NodoABB *nodo) {
    NodoABB *pArbol = nodo;
    while (pArbol != nullptr) {
        if (pArbol->izquierda==nullptr) {
            imprimirNodo(pArbol);
            pArbol = pArbol->derecha;
        } else {
            NodoABB *anterior = pArbol->izquierda;
            while (anterior->derecha!=nullptr and anterior->derecha!=pArbol)
                anterior = anterior->derecha;
            if (anterior->derecha==nullptr) {
                imprimirNodo(pArbol);
                anterior->derecha = pArbol;
                pArbol = pArbol->izquierda;
            } else {
                anterior->derecha = nullptr;
                pArbol = pArbol->derecha;
            }
        }
    }
}

int main() {
    struct ABB arbol;
    construir(arbol);

    insertarAbbIterativo(arbol,{100,'N'});
    insertarAbbIterativo(arbol,{50,'N'});
    insertarAbbIterativo(arbol,{150,'N'});
    insertarAbbIterativo(arbol,{25,'N'});
    insertarAbbIterativo(arbol,{75,'N'});
    insertarAbbIterativo(arbol,{125,'S'});
    insertarAbbIterativo(arbol,{175,'N'});
    insertarAbbIterativo(arbol,{110,'N'});
    insertarAbbIterativo(arbol,{140,'N'});
    insertarAbbIterativo(arbol,{200,'N'});
    insertarAbbIterativo(arbol,{105,'N'});
    insertarAbbIterativo(arbol,{115,'N'});
    insertarAbbIterativo(arbol,{130,'N'});
    //recorrerPostOrden(arbol);

    NodoABB *posSkyNerd = encontrarSkynerd(arbol);
    cout << endl;
    imprimirArbolPreOrden(posSkyNerd->izquierda);
    imprimirArbolPreOrden(posSkyNerd->derecha);
    cout << endl;

    eliminarArbol(posSkyNerd->izquierda);
    eliminarArbol(posSkyNerd->derecha);
    posSkyNerd->derecha=nullptr;
    posSkyNerd->izquierda=nullptr;
    cout << endl;
    imprimirArbolPreOrden(arbol.raiz);
    return 0;
}
