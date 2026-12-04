#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaPila/funcionesPila.h"

bool esHoja(struct NodoABB * nodo) {
    return nodo->izquierda==nullptr and nodo->derecha==nullptr;
}

bool tieneMayorPrioridad(struct ElementoABB &a, struct ElementoABB &b) {
    if (a.criticidad!=b.criticidad) return a.criticidad>b.criticidad;
    if (a.equipos!=b.equipos) return a.equipos>b.equipos;
    if (a.hora!=b.hora) return a.hora<b.hora;
    return a.codigo<b.codigo;
}

bool sonIguales(struct ElementoABB &a, struct ElementoABB &b) {
    return (a.codigo==b.codigo and a.equipos==b.equipos and a.criticidad==b.criticidad and a.hora==b.hora);
}

void insertarIterativo(struct ABB &arbol, struct ElementoABB elemento) {
    if (esArbolVacio(arbol)) plantarNodoArbolBinario(arbol.raiz,nullptr,elemento,nullptr);
    else {
        NodoABB *pArbol = arbol.raiz;
        while (pArbol != nullptr) {
            if (sonIguales(pArbol->elemento,elemento)) {cout<<"Ya fue insertado"<<endl; return;}
            if (tieneMayorPrioridad(pArbol->elemento,elemento)) {
                if (pArbol->izquierda!=nullptr) pArbol = pArbol->izquierda;
                else {
                    plantarNodoArbolBinario(pArbol->izquierda,nullptr,elemento,nullptr);
                    return;
                }
            } else {
                if (pArbol->derecha!=nullptr) pArbol = pArbol->derecha;
                else {
                    plantarNodoArbolBinario(pArbol->derecha,nullptr,elemento,nullptr);
                    return;
                }
            }
        }
    }
}

NodoABB* buscarNodo(struct ABB &arbol, struct ElementoABB ele) {
    NodoABB *pArbol = arbol.raiz;
    while (pArbol != nullptr) {
        if (sonIguales(pArbol->elemento, ele)) return pArbol;

        if (tieneMayorPrioridad(pArbol->elemento,ele)) pArbol = pArbol->izquierda;
        else pArbol = pArbol->derecha;
    }
    return nullptr;
}

void imprimirOrdenAtencionDescendente(struct ABB &arbol) {
    struct Pila aux;
    construir(aux);
    struct NodoABB *actual = arbol.raiz;
    int i=0;
    cout << "=== Parte 2: Orden de atencion descendente ==="<<endl;
    while (actual != nullptr or not esPilaVacia(aux)) {
        while (actual != nullptr) {
            apilar(aux,{actual->elemento.codigo,actual->elemento.criticidad,actual->elemento.equipos,actual->elemento.hora});
            actual = actual->derecha;
        }

        NodoABB *nodo = buscarNodo(arbol, {cimaPila(aux).codigo,cimaPila(aux).criticidad,cimaPila(aux).equipos,cimaPila(aux).hora});
        i++;
        cout<<"#"<<i<<": ";
        imprimirNodo(nodo);
        desapilar(aux);
        actual = nodo->izquierda;
    }
}

void encontrar(struct ABB &arbol, int cod, NodoABB *&pArbol, NodoABB *&padre) {
    struct Pila aux;
    construir(aux);
    struct NodoABB *actual = arbol.raiz;
    while (actual != nullptr or not esPilaVacia(aux)) {
        while (actual != nullptr) {
            apilar(aux,{actual->elemento.codigo,actual->elemento.criticidad,actual->elemento.equipos,actual->elemento.hora});
            actual = actual->derecha;
        }

        NodoABB *nodo = buscarNodo(arbol, {cimaPila(aux).codigo,cimaPila(aux).criticidad,cimaPila(aux).equipos,cimaPila(aux).hora});
        if (nodo->elemento.codigo==cod) pArbol = nodo;
        if ((nodo->izquierda != nullptr and nodo->izquierda->elemento.codigo==cod) or (nodo->derecha!=nullptr and nodo->derecha->elemento.codigo==cod)) padre = nodo;
        desapilar(aux);
        actual = nodo->izquierda;
    }
}

bool escalarIncidente(struct ABB &arbol, int cod, int criticidad, int equipos) {
    cout << "Escalado " << cod << " (Crit=" << criticidad << ", Equipos=" << equipos << "): ";
    NodoABB *pArbol=nullptr, *padre=nullptr;
    encontrar(arbol, cod, pArbol,padre);
    if (pArbol == nullptr) {
        cout << "No encontrado."<<endl;
        return false;
    }
    ElementoABB ele = pArbol->elemento;
    ele.criticidad = criticidad;
    ele.equipos = equipos;

    if (pArbol->izquierda==nullptr or pArbol->derecha==nullptr) {
        NodoABB *hijo;
        if (pArbol->izquierda!=nullptr) hijo = pArbol->izquierda;
        else hijo = pArbol->derecha;

        if (padre==nullptr) arbol.raiz = hijo;
        else if (padre->izquierda == pArbol) padre->izquierda = hijo;
        else padre->derecha = hijo;
        delete pArbol;
    } else {
        NodoABB *sucesor = pArbol->derecha, *padreSuc=pArbol;
        while (sucesor->izquierda!=nullptr) {
            padreSuc=sucesor;
            sucesor = sucesor->izquierda;
        }
        pArbol->elemento = sucesor->elemento;
        if (padreSuc==pArbol) padreSuc->derecha = sucesor->derecha;
        else padreSuc->izquierda = sucesor->derecha;
        delete sucesor;
    }
    cout << "Actualizado." << endl;
    insertarIterativo(arbol, ele);
    return true;
}

int main() {
    struct ABB arbol;
    construir(arbol);

    cout << "=== Parte 1: ABB construido con 10 incidentes ==="<<endl;
    insertarIterativo(arbol,{105,4,8,1030});
    insertarIterativo(arbol,{102,3,20,800});
    insertarIterativo(arbol,{103,5,2,845});
    insertarIterativo(arbol,{101,5,2,900});
    insertarIterativo(arbol,{107,4,12,940});
    insertarIterativo(arbol,{109,4,12,1115});
    insertarIterativo(arbol,{110,5,6,915});
    insertarIterativo(arbol,{104,2,15,730});
    insertarIterativo(arbol,{108,3,20,800});
    insertarIterativo(arbol,{106,4,8,950});

    imprimirOrdenAtencionDescendente(arbol);
    cout<<endl<<"=== Escalado de incidentes ==="<<endl;
    escalarIncidente(arbol,105,5,10);
    escalarIncidente(arbol,108,4,25);
    escalarIncidente(arbol,999,5,1);

    cout << "[Orden de atencion descendente luego de escalados]" << endl;
    imprimirOrdenAtencionDescendente(arbol);

    return 0;
}
