#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>

using namespace std;

class Digrafo {
private:
    struct Snapshot {
        vector<vector<int>> adj;
    };

    vector<vector<int>> adj;
    stack<Snapshot> historial;

    void guardarEstado() {
        historial.push({adj});
    }

    bool valido(int v) const {
        return v >= 0 && v < static_cast<int>(adj.size());
    }

public:
    void agregarVertice() {
        guardarEstado();
        adj.emplace_back();
        cout << "Vertice " << adj.size() - 1 << " creado.\n";
    }

    void agregarArista(int o, int d) {
        if (!valido(o) || !valido(d)) {
            cout << "Vertices invalidos.\n";
            return;
        }
        guardarEstado();
        if (find(adj[o].begin(), adj[o].end(), d) == adj[o].end()) {
            adj[o].push_back(d);
            cout << "Arista " << o << " -> " << d << " agregada.\n";
        } else {
            historial.pop();
            cout << "Esa arista ya existe.\n";
        }
    }

    void editarArista(int o, int destinoViejo, int destinoNuevo) {
        if (!valido(o) || !valido(destinoNuevo)) {
            cout << "Vertices invalidos.\n";
            return;
        }
        auto it = find(adj[o].begin(), adj[o].end(), destinoViejo);
        if (it == adj[o].end()) {
            cout << "No existe la arista " << o << " -> " << destinoViejo << ".\n";
            return;
        }
        guardarEstado();
        *it = destinoNuevo;
        cout << "Arista actualizada: " << o << " -> " << destinoNuevo << ".\n";
    }

    void eliminarArista(int o, int d) {
        if (!valido(o) || !valido(d)) {
            cout << "Vertices invalidos.\n";
            return;
        }
        guardarEstado();
        auto tamAntes = adj[o].size();
        adj[o].erase(remove(adj[o].begin(), adj[o].end(), d), adj[o].end());
        if (adj[o].size() < tamAntes) {
            cout << "Arista " << o << " -> " << d << " eliminada.\n";
        } else {
            historial.pop();
            cout << "No existia esa arista.\n";
        }
    }

    void mostrar() const {
        cout << "\n--- DIGRAFO ---\n";
        for (size_t i = 0; i < adj.size(); ++i) {
            cout << i << " -> ";
            for (int d : adj[i]) cout << d << " ";
            cout << "\n";
        }
    }

    void bfs(int inicio) const {
        if (!valido(inicio)) {
            cout << "Vertice inicial invalido.\n";
            return;
        }
        vector<bool> visit(adj.size(), false);
        queue<int> q;
        visit[inicio] = true;
        q.push(inicio);
        cout << "BFS: ";
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << u << " ";
            for (int v : adj[u]) {
                if (!visit[v]) {
                    visit[v] = true;
                    q.push(v);
                }
            }
        }
        cout << "\n";
    }

    void grados(int v) const {
        if (!valido(v)) {
            cout << "Vertice invalido.\n";
            return;
        }
        int salida = static_cast<int>(adj[v].size());
        int entrada = 0;
        for (size_t i = 0; i < adj.size(); ++i) {
            if (find(adj[i].begin(), adj[i].end(), v) != adj[i].end()) {
                entrada++;
            }
        }
        cout << "Vertice " << v << " -> Grado entrada: " << entrada
             << ", Grado salida: " << salida << "\n";
    }

    void restaurar() {
        if (historial.empty()) {
            cout << "No hay cambios para restaurar.\n";
            return;
        }
        adj = historial.top().adj;
        historial.pop();
        cout << "Digrafo restaurado al estado anterior.\n";
    }
};

int main() {
    Digrafo dg;
    int op, a, b, c;

    do {
        cout << "\n[DIGRAFO]\n"
             << "1. Agregar vertice\n"
             << "2. Agregar arista dirigida\n"
             << "3. Editar destino de una arista\n"
             << "4. Eliminar arista\n"
             << "5. Mostrar digrafo\n"
             << "6. Recorrido BFS\n"
             << "7. Ver grados (entrada/salida)\n"
             << "8. Restaurar (Deshacer)\n"
             << "0. Salir\n"
             << "Opcion: ";
        if (!(cin >> op)) break;

        switch (op) {
            case 1:
                dg.agregarVertice();
                break;
            case 2:
                cout << "Origen y destino: ";
                cin >> a >> b;
                dg.agregarArista(a, b);
                break;
            case 3:
                cout << "Origen, destino actual y nuevo destino: ";
                cin >> a >> b >> c;
                dg.editarArista(a, b, c);
                break;
            case 4:
                cout << "Origen y destino: ";
                cin >> a >> b;
                dg.eliminarArista(a, b);
                break;
            case 5:
                dg.mostrar();
                break;
            case 6:
                cout << "Vertice inicial: ";
                cin >> a;
                dg.bfs(a);
                break;
            case 7:
                cout << "Vertice: ";
                cin >> a;
                dg.grados(a);
                break;
            case 8:
                dg.restaurar();
                break;
        }
    } while (op != 0);

    return 0;
}