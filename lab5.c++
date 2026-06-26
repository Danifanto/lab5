#include <iostream>

using namespace std;
// ==================== Clase nodo ====================
class Nodo {
public:
    int dato;
    Nodo* izq;
    Nodo* der;

    Nodo(int valor) {
        dato = valor;
        izq = nullptr;
        der = nullptr;
    }
};

// ===================== Clase arbol binario =====================
class ArbolBinaro {
    private:
    Nodo* raiz;
    // ========== insertar (recursivo)==========
    Nodo* insertar(Nodo* nodo, int valor){
        if (nodo == nullptr) {
            return new Nodo(valor);
        }

        if (valor < nodo->dato) {
            nodo->izq = insertar(nodo->izq, valor);
        } else if (valor > nodo->dato ) {
            nodo->der = insertar(nodo->der, valor);
        }
        return nodo;
    }
// ========== buscar ==========
    bool buscar(Nodo* nodo, int valor) {
        if(nodo == nullptr) {
            return false;
        }
        if (nodo->dato == valor) {
            return true;
        }
        if (valor < nodo->dato) {
            return buscar (nodo->izq,valor);
        }else {
            return buscar(nodo->der,valor);
        }
    }

    // ========== recorridos ==========
    void preorden(Nodo* nodo){
        if (nodo != nullptr){
            cout << nodo -> dato << " ";
            preorden(nodo->izq);
            preorden(nodo->der);
        }
    }
    
    void inorden(Nodo* nodo){
        if (nodo != nullptr){
            inorden(nodo->izq);
            cout << nodo -> dato << " ";
            inorden(nodo->der);
        }
    }

    void postorden(Nodo* nodo) {
        if (nodo != nullptr) {
            postorden(nodo->izq);
            postorden(nodo->der);
            cout << nodo->dato << " ";
        }
    }
    // ========== calcular altura ==========
    int altura(Nodo* nodo) {
        if (nodo == nullptr) {
            return 0;
        }
        int altIzq = altura(nodo->izq);
        int altDer = altura(nodo->der);
        return 1 + max(altIzq, altDer);

    }

    // ========== contar nodos internos(tiene almenos 1 hijito) ============
    int contarNodosInternos(Nodo* nodo){
        if(nodo == nullptr) {
            return 0;
        }
        // si tienes al menos un hijo
        if(nodo->izq != nullptr || nodo->der != nullptr) {
            return 1 + contarNodosInternos(nodo->izq) + contarNodosInternos(nodo->der);
        }
        return contarNodosInternos(nodo->izq) + contarNodosInternos(nodo->der);
    }

    // =========== calcular lingtud de camino interno (LCI)====================
    //suma de los niveles de todos los nodos internos, raiz = nivel 1
    int calcularLCI(Nodo* nodo, int nivel) {
        if (nodo == nullptr){
            return 0;
        }
        int suma = 0;
        // si es nodo interno (tiene al menos un hijo)
        if (nodo->izq != nullptr || nodo->der != nullptr){
            suma += nivel;
        }
        suma += calcularLCI(nodo->izq, nivel + 1);
        suma += calcularLCI(nodo->der, nivel + 1);
        return suma;
    }
    
    // =========== calcular longitud de camino externo (LCE)=========
    // Suma de los niveles de todos las hojas nulas,
    int calcularLCE(Nodo* nodo, int nivel) {
        if (nodo == nullptr) {
            //nodo nulo cuenta como hoja externa en el nivel actual
            return nivel;
        }
        return calcularLCE(nodo->izq, nivel + 1) + calcularLCE(nodo->der, nivel + 1);
    }

    //================ contar nodos externos (hojas nulas)================
    int contarNodosExternos(Nodo* nodo, int nivel) {
        if(nodo == nullptr) {
            return 1;
        }
        return contarNodosExternos(nodo->izq, nivel + 1) + contarNodosExternos(nodo->der, nivel + 1);
    }
    
public:
    ArbolBinaro(){
        raiz = nullptr;
    }

    void insertar(int valor) {
        raiz = insertar(raiz, valor);
        cout << " Nodo" << valor << "insertado correctamente.\n";
    }

    void buscar (int valor) {
        if (buscar(raiz, valor)) {
            cout << "el valor " << valor << "si esta en el arbol.\n";
        }else {
            cout << "el valor" << valor << "no esta en el arbol\n";
        }
    }
    void mostrarPreorden() {
        if (raiz == nullptr) {
            cout << "El arbol esta vacio.\n";
            return;
        }
        cout << "recorrido preorden: ";
        preorden(raiz);
        cout << endl;
    }

    void mostrarInorden() {
        if (raiz == nullptr) {
            cout << " el arbol esta vacio.\n";
            return;
        }
        cout << "recorrido inorder: ";
        inorden(raiz);
        cout << endl;
    }
    void mostrarPostorden() {
        if (raiz == nullptr) {
            cout << " el arbol esta vacio.\n";
            return;
        }
        cout << "recorrido postorden: ";
        postorden(raiz);
        cout << endl;
    }
    void mostrarMetricas() {
        if (raiz == nullptr) {
            cout <<"el arbol esta vacio. no se pueden calcular metricas.\n";
            return;
        }

        int alt = altura(raiz);
        int nodosInternos = contarNodosInternos(raiz);
        int LCI = calcularLCI(raiz, 1);
        int LCE = calcularLCE(raiz, 1);
        int nodosExternos = contarNodosExternos(raiz, 1);

        cout << "\n============ Metricas del arbol ===========\n";
        cout << " altura del arbol: " << alt << endl;
        cout << " nodos internos (con al menos un hijo):" << nodosInternos << endl;
        cout << "nodos externos (hojas nulas):"<< nodosExternos << endl;
        cout << "longitud  de camino interno (LCI): " << LCI << endl;
        cout << "longitud  de camino Externo (LCE): " << LCI << endl;

        if (nodosInternos > 0) {
            cout << "Promedio LIC (LCIM): " << (float)LCI / nodosInternos << endl;
        }
        if (nodosExternos > 0) {
            cout << "Promedio LCE (LCEM): " << (float)LCE / nodosExternos << endl;
        }
        cout << "===================================\n";
    }
};

// ========================== Menus principal ===================================
int main() {
    ArbolBinaro arbol;
    int opcion, valor;

    cout << "\n ================= arbol binario de busqueda ======= \n";

    do {
        cout<<"\n|------------------------------------------------|\n ";
        cout << "| 1.   insertar valor                            |\n";
        cout << "| 2.   buscar valor                              |\n";
        cout << "| 3.   recorrido preorden                        |\n";
        cout << "| 4.   recorrido inorden                         |\n";
        cout << "| 5.   recorrido postorden                       |\n";
        cout << "| 6.   ver metricas del arbol                    |\n";
        cout << "| 7.   salir                                     |\n";
        cout << "|________________________________________________|\n";
        cout << " elige una opcion: ";
        cin >> opcion;
        switch (opcion){
        case 1:
            cout << "ingrese un numero (escribe -1 para terminar de insertar):\n";
            while(true) {
                cout << "  valor: ";
                cin >> valor;
                if(valor == -1) break;
                arbol.insertar(valor);
            }
            break;
        case 2:
            cout << "que numero quieres buscar?: ";
            cin >> valor;
            arbol.buscar(valor);
            break;

        case 3:
            arbol.mostrarPreorden();
            break;
        case 4:
            arbol.mostrarInorden();
            break;
        case 5:
            arbol.mostrarPostorden();
            break;
        case 6:
            arbol.mostrarMetricas();
            break;
        case 7:
            cout << " hasta luego, brother! arbol eliminado. \n";
            break;
        
        default:
            cout <<"opcion no valida, vuelva a intenatrlo.\n"; 
        }

    } while(opcion != 7);

    return 0;
} 