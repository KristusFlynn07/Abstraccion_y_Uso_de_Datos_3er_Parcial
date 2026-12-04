#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>

class ArbolPO {
private:
    struct Nodo {
        int id;
        std::string etiqueta;
        std::vector<int> hijos;
    };
    std::vector<Nodo> nodos;

    void imprimirRec(int idx, int nivel) const {
        if (idx < 0 || idx >= static_cast<int>(nodos.size())) return;
        for (int i = 0; i < nivel; ++i) std::cout << "  ";
        std::cout << "- [" << nodos[idx].id << "] " << nodos[idx].etiqueta << "\n";
        for (size_t i = 0; i < nodos[idx].hijos.size(); ++i) {
            imprimirRec(nodos[idx].hijos[i], nivel + 1);
        }
    }

public:
    void agregarNodo(int id, const std::string& etiqueta) {
        nodos.push_back({id, etiqueta, {}});
    }

    void agregarHijo(int padreIdx, int hijoIdx) {
        if (padreIdx >= 0 && padreIdx < static_cast<int>(nodos.size()) &&
            hijoIdx >= 0 && hijoIdx < static_cast<int>(nodos.size())) {
            nodos[padreIdx].hijos.push_back(hijoIdx);
        }
    }

    size_t totalNodos() const { return nodos.size(); }

    void mostrar(int raizIdx = 0) const {
        std::cout << "=== ARBOL ===\n";
        if (nodos.empty()) {
            std::cout << "(Arbol vacio)\n";
            return;
        }
        imprimirRec(raizIdx, 0);
    }
};

class DigrafoDijkstraPO {
private:
    struct Arista {
        int origen;
        int destino;
        int costo; // distancia / costo economico
    };

    int numNodos;
    bool esDirigido;
    std::vector<std::string> nombres;
    std::vector<Arista> aristas;

public:
    DigrafoDijkstraPO(int n = 0, bool dirigido = true)
        : numNodos(n), esDirigido(dirigido), nombres(n, "") {}

    int getNumNodos() const { return numNodos; }
    bool getEsDirigido() const { return esDirigido; }

    void configurarRed(int n, bool dirigido) {
        numNodos = (n < 0) ? 0 : n;
        esDirigido = dirigido;
        nombres.assign(numNodos, "");
        aristas.clear();
    }

    void setNombre(int idx, const std::string& nombre) {
        if (idx >= 0 && idx < numNodos) nombres[idx] = nombre;
    }

    void agregarArista(int origen, int destino, int costo) {
        if (origen < 0 || origen >= numNodos || destino < 0 || destino >= numNodos) {
            std::cout << "Indice de nodo fuera de rango.\n";
            return;
        }
        aristas.push_back({origen, destino, costo});
        if (!esDirigido) {
            aristas.push_back({destino, origen, costo});
        }
    }

    void mostrarNodos() const {
        std::cout << "--- NODOS ---\n";
        for (int i = 0; i < numNodos; ++i) {
            std::string nom = nombres[i].empty() ? ("N" + std::to_string(i)) : nombres[i];
            std::cout << "  [" << i << "] " << nom << "\n";
        }
    }

    void mostrarGrados() const {
        std::vector<int> entrada(numNodos, 0);
        std::vector<int> salida(numNodos, 0);

        for (size_t i = 0; i < aristas.size(); ++i) {
            salida[aristas[i].origen]++;
            entrada[aristas[i].destino]++;
        }

        std::cout << (esDirigido ? "=== GRADOS DEL DIGRAFO ===\n" : "=== GRADOS DEL GRAFO ===\n");
        for (int i = 0; i < numNodos; ++i) {
            std::string nom = nombres[i].empty() ? ("N" + std::to_string(i)) : nombres[i];
            if (esDirigido) {
                std::cout << nom << " (" << i << "): entrada=" << entrada[i]
                          << ", salida=" << salida[i] << "\n";
            } else {
                std::cout << nom << " (" << i << "): grado=" << salida[i] << "\n";
            }
        }
    }

    void rutaMasCortaYEconomica(int inicio, int fin) const {
        if (inicio < 0 || inicio >= numNodos || fin < 0 || fin >= numNodos) {
            std::cout << "Origen o destino invalido.\n";
            return;
        }

        const int INF = std::numeric_limits<int>::max();
        std::vector<int> dist(numNodos, INF);
        std::vector<int> previo(numNodos, -1);
        std::vector<bool> vis(numNodos, false);

        dist[inicio] = 0;

        for (int step = 0; step < numNodos; ++step) {
            int u = -1, mejor = INF;
            for (int i = 0; i < numNodos; ++i) {
                if (!vis[i] && dist[i] < mejor) {
                    mejor = dist[i];
                    u = i;
                }
            }
            if (u == -1 || u == fin) break;
            vis[u] = true;

            for (size_t i = 0; i < aristas.size(); ++i) {
                if (aristas[i].origen == u) {
                    int v = aristas[i].destino;
                    int w = aristas[i].costo;
                    if (!vis[v] && dist[u] != INF && dist[u] + w < dist[v]) {
                        dist[v] = dist[u] + w;
                        previo[v] = u;
                    }
                }
            }
        }

        std::cout << "=== DIJKSTRA (RUTA MAS CORTA Y ECONOMICA) ===\n";
        if (dist[fin] == INF) {
            std::cout << "No hay ruta disponible entre los nodos.\n";
            return;
        }

        std::vector<int> camino;
        for (int cur = fin; cur != -1; cur = previo[cur]) camino.push_back(cur);
        std::reverse(camino.begin(), camino.end());

        std::cout << "Costo/distancia minima: " << dist[fin] << "\nRuta: ";
        for (size_t i = 0; i < camino.size(); ++i) {
            int idx = camino[i];
            std::string nom = nombres[idx].empty() ? std::to_string(idx) : nombres[idx];
            std::cout << nom << "[" << idx << "]";
            if (i + 1 < camino.size()) std::cout << " -> ";
        }
        std::cout << "\n";
    }

    bool guardarEnArchivo(const std::string& archivo) const {
        std::ofstream out(archivo.c_str());
        if (!out.is_open()) {
            std::cerr << "Error al guardar '" << archivo << "'.\n";
            return false;
        }
        out << numNodos << " " << (esDirigido ? 1 : 0) << "\n";
        for (int i = 0; i < numNodos; ++i) {
            out << i << " " << (nombres[i].empty() ? ("N" + std::to_string(i)) : nombres[i]) << "\n";
        }
        out << aristas.size() << "\n";
        for (size_t i = 0; i < aristas.size(); ++i) {
            out << aristas[i].origen << " " << aristas[i].destino << " " << aristas[i].costo << "\n";
        }
        out.close();
        return true;
    }

    bool cargarDesdeArchivo(const std::string& archivo) {
        std::ifstream in(archivo.c_str());
        if (!in.is_open()) {
            std::cerr << "Error al leer '" << archivo << "'.\n";
            return false;
        }
        int dir = 1;
        in >> numNodos >> dir;
        esDirigido = (dir != 0);
        nombres.assign(numNodos, "");
        aristas.clear();

        for (int i = 0; i < numNodos; ++i) {
            int idx = 0;
            std::string nom;
            in >> idx >> nom;
            if (idx >= 0 && idx < numNodos) nombres[idx] = nom;
        }

        size_t m = 0;
        in >> m;
        for (size_t i = 0; i < m; ++i) {
            int u = 0, v = 0, c = 0;
            in >> u >> v >> c;
            aristas.push_back({u, v, c});
        }
        in.close();
        return true;
    }
};

void limpiarEntrada4() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    ArbolPO arbol;
    arbol.agregarNodo(0, "Raiz");
    arbol.agregarNodo(1, "RamaA");
    arbol.agregarNodo(2, "RamaB");
    arbol.agregarHijo(0, 1);
    arbol.agregarHijo(0, 2);

    DigrafoDijkstraPO red(4, true);
    red.setNombre(0, "Inicio");
    red.setNombre(1, "Paso1");
    red.setNombre(2, "Paso2");
    red.setNombre(3, "Meta");
    red.agregarArista(0, 1, 7);
    red.agregarArista(0, 2, 18);
    red.agregarArista(1, 2, 6);
    red.agregarArista(2, 3, 5);

    const std::string archivo = "codigo4_interactivo.txt";
    int opcion = -1;

    do {
        std::cout << "\n=== MENU PUNTO 4: ARBOL, GRADOS, DIGRAFO Y DIJKSTRA ===\n";
        std::cout << "1. Mostrar arbol\n";
        std::cout << "2. Agregar nodo o hijo al arbol\n";
        std::cout << "3. Crear/reiniciar red (grafo o digrafo)\n";
        std::cout << "4. Agregar conexion (origen -> destino con costo)\n";
        std::cout << "5. Mostrar nodos y grados\n";
        std::cout << "6. Calcular ruta mas corta y economica (Dijkstra)\n";
        std::cout << "7. Guardar red en archivo\n";
        std::cout << "8. Cargar red desde archivo\n";
        std::cout << "0. Salir\n";
        std::cout << "Elige una opcion: ";

        if (!(std::cin >> opcion)) {
            limpiarEntrada4();
            std::cout << "Entrada invalida.\n";
            continue;
        }

        if (opcion == 1) {
            arbol.mostrar(0);
        } else if (opcion == 2) {
            int sub;
            std::cout << "1 = Agregar nodo, 2 = Conectar padre -> hijo (por indice): ";
            std::cin >> sub;
            if (sub == 1) {
                int id;
                std::string etiq;
                std::cout << "ID del nodo: ";
                std::cin >> id;
                std::cout << "Etiqueta (sin espacios): ";
                std::cin >> etiq;
                arbol.agregarNodo(id, etiq);
            } else if (sub == 2) {
                int p, h;
                arbol.mostrar(0);
                std::cout << "Indice padre: ";
                std::cin >> p;
                std::cout << "Indice hijo: ";
                std::cin >> h;
                arbol.agregarHijo(p, h);
            }
        } else if (opcion == 3) {
            int n, dir;
            std::cout << "Cantidad de nodos: ";
            std::cin >> n;
            std::cout << "Tipo (1 = Digrafo, 0 = Grafo no dirigido): ";
            std::cin >> dir;
            red.configurarRed(n, dir != 0);
            for (int i = 0; i < n; ++i) {
                std::string nom;
                std::cout << "Nombre del nodo " << i << " (sin espacios): ";
                std::cin >> nom;
                red.setNombre(i, nom);
            }
        } else if (opcion == 4) {
            int u, v, c;
            red.mostrarNodos();
            std::cout << "Origen (indice): ";
            std::cin >> u;
            std::cout << "Destino (indice): ";
            std::cin >> v;
            std::cout << "Costo/distancia: ";
            std::cin >> c;
            red.agregarArista(u, v, c);
        } else if (opcion == 5) {
            red.mostrarNodos();
            red.mostrarGrados();
        } else if (opcion == 6) {
            int ini, fin;
            red.mostrarNodos();
            std::cout << "Nodo inicio: ";
            std::cin >> ini;
            std::cout << "Nodo destino: ";
            std::cin >> fin;
            red.rutaMasCortaYEconomica(ini, fin);
        } else if (opcion == 7) {
            if (red.guardarEnArchivo(archivo)) {
                std::cout << "Guardado en '" << archivo << "'.\n";
            }
        } else if (opcion == 8) {
            if (red.cargarDesdeArchivo(archivo)) {
                std::cout << "Cargado desde '" << archivo << "'.\n";
            }
        }
    } while (opcion != 0);

    return 0;
}