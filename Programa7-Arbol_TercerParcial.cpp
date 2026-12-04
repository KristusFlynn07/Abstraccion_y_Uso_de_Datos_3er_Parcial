#include <iostream>
#include <vector>
#include <stack>

using namespace std;

class ArbolABB {
private:
    struct Nodo {
        int dato;
        Nodo *izq, *der;
        explicit Nodo(int val) : dato(val), izq(nullptr), der(nullptr) {}
    };

    Nodo* raiz = nullptr;
    stack<vector<int>> historial;

    Nodo* insertarRec(Nodo* r, int val, bool& ok) {
        if (!r) {
            ok = true;
            return new Nodo(val);
        }
        if (val < r->dato) r->izq = insertarRec(r->izq, val, ok);
        else if (val > r->dato) r->der = insertarRec(r->der, val, ok);
        return r;
    }

    Nodo* buscarMin(Nodo* r) const {
        while (r && r->izq) r = r->izq;
        return r;
    }

    Nodo* eliminarRec(Nodo* r, int val, bool& ok) {
        if (!r) return nullptr;
        if (val < r->dato) {
            r->izq = eliminarRec(r->izq, val, ok);
        } else if (val > r->dato) {
            r->der = eliminarRec(r->der, val, ok);
        } else {
            ok = true;
            if (!r->izq) {
                Nodo* t = r->der;
                delete r;
                return t;
            }
            if (!r->der) {
                Nodo* t = r->izq;
                delete r;
                return t;
            }
            Nodo* suc = buscarMin(r->der);
            r->dato = suc->dato;
            r->der = eliminarRec(r->der, suc->dato, ok);
        }
        return r;
    }

    bool buscarRec(Nodo* r, int val) const {
        if (!r) return false;
        if (val == r->dato) return true;
        return val < r->dato ? buscarRec(r->izq, val) : buscarRec(r->der, val);
    }

    void preordenVec(Nodo* r, vector<int>& out) const {
        if (!r) return;
        out.push_back(r->dato);
        preordenVec(r->izq, out);
        preordenVec(r->der, out);
    }

    void inordenRec(Nodo* r) const {
        if (r) {
            inordenRec(r->izq);
            cout << r->dato << " ";
            inordenRec(r->der);
        }
    }

    void preordenRec(Nodo* r) const {
        if (r) {
            cout << r->dato << " ";
            preordenRec(r->izq);
            preordenRec(r->der);
        }
    }

    void postordenRec(Nodo* r) const {
        if (r) {
            postordenRec(r->izq);
            postordenRec(r->der);
            cout << r->dato << " ";
        }
    }

    void mostrarRec(Nodo* r, int nivel) const {
        if (!r) return;
        mostrarRec(r->der, nivel + 1);
        for (int i = 0; i < nivel; ++i) cout << "    ";
        cout << r->dato << "\n";
        mostrarRec(r->izq, nivel + 1);
    }

    void destruirRec(Nodo* r) {
        if (!r) return;
        destruirRec(r->izq);
        destruirRec(r->der);
        delete r;
    }

    void guardarEstado() {
        vector<int> snap;
        preordenVec(raiz, snap);
        historial.push(snap);
    }

public:
    ~ArbolABB() {
        destruirRec(raiz);
    }

    void insertar(int val) {
        guardarEstado();
        bool ok = false;
        raiz = insertarRec(raiz, val, ok);
        if (ok) {
            cout << "Insertado " << val << ".\n";
        } else {
            historial.pop();
            cout << "El valor " << val << " ya existe en el arbol.\n";
        }
    }

    void editar(int viejo, int nuevo) {
        if (!buscarRec(raiz, viejo)) {
            cout << "No existe el valor " << viejo << ".\n";
            return;
        }
        if (buscarRec(raiz, nuevo)) {
            cout << "El nuevo valor " << nuevo << " ya existe.\n";
            return;
        }
        guardarEstado();
        bool ok = false;
        raiz = eliminarRec(raiz, viejo, ok);
        raiz = insertarRec(raiz, nuevo, ok);
        cout << "Valor editado de " << viejo << " a " << nuevo << ".\n";
    }

    void eliminar(int val) {
        guardarEstado();
        bool ok = false;
        raiz = eliminarRec(raiz, val, ok);
        if (ok) {
            cout << "Eliminado " << val << ".\n";
        } else {
            historial.pop();
            cout << "No existe el valor " << val << ".\n";
        }
    }

    bool buscar(int val) const {
        return buscarRec(raiz, val);
    }

    void recorridos() const {
        cout << "Inorden:   "; inordenRec(raiz); cout << "\n";
        cout << "Preorden:  "; preordenRec(raiz); cout << "\n";
        cout << "Postorden: "; postordenRec(raiz); cout << "\n";
    }

    void mostrar() const {
        cout << "\n--- ARBOL ABB ---\n";
        if (!raiz) cout << "(vacio)\n";
        else mostrarRec(raiz, 0);
    }

    void restaurar() {
        if (historial.empty()) {
            cout << "No hay cambios para restaurar.\n";
            return;
        }
        vector<int> snap = historial.top();
        historial.pop();
        destruirRec(raiz);
        raiz = nullptr;
        bool dummy = false;
        for (int v : snap) raiz = insertarRec(raiz, v, dummy);
        cout << "Arbol restaurado al estado anterior.\n";
    }
};

int main() {
    ArbolABB abb;
    int op, a, b;

    do {
        cout << "\n[ARBOL BINARIO DE BUSQUEDA]\n"
             << "1. Insertar valor\n"
             << "2. Editar valor\n"
             << "3. Eliminar valor\n"
             << "4. Buscar valor\n"
             << "5. Ver recorridos (In/Pre/Post)\n"
             << "6. Mostrar arbol\n"
             << "7. Restaurar (Deshacer)\n"
             << "0. Salir\n"
             << "Opcion: ";
        if (!(cin >> op)) break;

        switch (op) {
            case 1:
                cout << "Valor a insertar: ";
                cin >> a;
                abb.insertar(a);
                break;
            case 2:
                cout << "Valor actual y nuevo valor: ";
                cin >> a >> b;
                abb.editar(a, b);
                break;
            case 3:
                cout << "Valor a eliminar: ";
                cin >> a;
                abb.eliminar(a);
                break;
            case 4:
                cout << "Valor a buscar: ";
                cin >> a;
                cout << (abb.buscar(a) ? "SI existe.\n" : "NO existe.\n");
                break;
            case 5:
                abb.recorridos();
                break;
            case 6:
                abb.mostrar();
                break;
            case 7:
                abb.restaurar();
                break;
        }
    } while (op != 0);

    return 0;
}