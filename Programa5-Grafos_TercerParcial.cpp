#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <string>

using namespace std;

class GrafoNoDirigido {
private:
    struct Snapshot {
        vector<string> etiquetas;
        vector<vector<int>> adj;
    };

    vector<string> etiquetas;
    vector<vector<int>> adj;
    stack<Snapshot> historial;

    void guardarEstado() {
        historial.push({etiquetas, adj});
    }

    bool valido(int v) const {
        return v >= 0 && v < static_cast<int>(adj.size());
    }

public:
    void agregarVertice(const string& nombre = "") {
        guardarEstado();
        int idx = static_cast<int>(adj.size());
        etiquetas.push_back(nombre.empty() ? "V" + to_string(idx) : nombre);
        adj.emplace_back();
        cout << "Vertice [" << idx << "] (" << etiquetas[idx] << ") agregado.\n";
    }

    void editarVertice(int v, const string& nuevoNombre) {
        if (!valido(v)) {
            cout << "Vertice invalido.\n";
            return;
        }
        guardarEstado();
        etiquetas[v] = nuevoNombre;
        cout << "Vertice [" << v << "] actualizado a '" << nuevoNombre << "'.\n";
    }

    void agregarArista(int u, int v) {
        if (!valido(u) || !valido(v) || u == v) {
            cout << "Arista invalida.\n";
            return;
        }
        guardarEstado();
        if (find(adj[u].begin(), adj[u].end(), v) == adj[u].end()) {
            adj[u].push_back(v);
            adj[v].push_back(u);
            cout << "Arista " << u << " <-> " << v << " agregada.\n";
        } else {
            historial.pop();
            cout << "La arista ya existe.\n";
        }
    }

    void eliminarArista(int u, int v) {
        if (!valido(u) || !valido(v)) {
            cout << "Vertices invalidos.\n";
            return;
        }
        guardarEstado();
        auto tamAntes = adj[u].size();
        adj[u].erase(remove(adj[u].begin(), adj[u].end(), v), adj[u].end());
        adj[v].erase(remove(adj[v].begin(), adj[v].end(), u), adj[v].end());
        if (adj[u].size() < tamAntes) {
            cout << "Arista " << u << " - " << v << " eliminada.\n";
        } else {
            historial.pop();
            cout << "No existia esa arista.\n";
        }
    }

    void mostrar() const {
        cout << "\n--- GRAFO NO DIRIGIDO ---\n";
        for (size_t i = 0; i < adj.size(); ++i) {
            cout << "[" << i << "] (" << etiquetas[i] << ") -> ";
            for (int vec : adj[i]) cout << vec << " ";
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

    void dfsUtil(int u, vector<bool>& visit) const {
        visit[u] = true;
        cout << u << " ";
        for (int v : adj[u]) {
            if (!visit[v]) dfsUtil(v, visit);
        }
    }

    void dfs(int inicio) const {
        if (!valido(inicio)) {
            cout << "Vertice inicial invalido.\n";
            return;
        }
        vector<bool> visit(adj.size(), false);
        cout << "DFS: ";
        dfsUtil(inicio, visit);
        cout << "\n";
    }

    void restaurar() {
        if (historial.empty()) {
            cout << "No hay cambios para restaurar.\n";
            return;
        }
        Snapshot s = historial.top();
        historial.pop();
        etiquetas = s.etiquetas;
        adj = s.adj;
        cout << "Grafo restaurado al estado anterior.\n";
    }
};

int main() {
    GrafoNoDirigido g;
    int op, a, b;
    string texto;

    do {
        cout << "\n[GRAFO NO DIRIGIDO]\n"
             << "1. Agregar vertice\n"
             << "2. Editar nombre de vertice\n"
             << "3. Agregar arista\n"
             << "4. Eliminar arista\n"
             << "5. Mostrar grafo\n"
             << "6. Recorrido BFS\n"
             << "7. Recorrido DFS\n"
             << "8. Restaurar (Deshacer)\n"
             << "0. Salir\n"
             << "Opcion: ";
        if (!(cin >> op)) break;

        switch (op) {
            case 1:
                cout << "Nombre del vertice (o '-' para automatico): ";
                cin >> texto;
                g.agregarVertice(texto == "-" ? "" : texto);
                break;
            case 2:
                cout << "Indice del vertice y nuevo nombre: ";
                cin >> a >> texto;
                g.editarVertice(a, texto);
                break;
            case 3:
                cout << "Origen y destino: ";
                cin >> a >> b;
                g.agregarArista(a, b);
                break;
            case 4:
                cout << "Origen y destino: ";
                cin >> a >> b;
                g.eliminarArista(a, b);
                break;
            case 5:
                g.mostrar();
                break;
            case 6:
                cout << "Vertice inicial: ";
                cin >> a;
                g.bfs(a);
                break;
            case 7:
                cout << "Vertice inicial: ";
                cin >> a;
                g.dfs(a);
                break;
            case 8:
                g.restaurar();
                break;
        }
    } while (op != 0);

    return 0;
}