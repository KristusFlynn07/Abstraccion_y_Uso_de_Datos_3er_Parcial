#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

class Vertice {
public:
    int indice;
    string etiqueta;
    int distanciaMinima;

    Vertice() : indice(0), etiqueta("Sin_Etiqueta"), distanciaMinima(9999) {}
    Vertice(int idx, string etq, int dist) : indice(idx), etiqueta(etq), distanciaMinima(dist) {}
};

class NodoLista {
public:
    int vertice;
    NodoLista* siguiente;
    NodoLista(int v) : vertice(v), siguiente(nullptr) {}
};

class ListaADT {
private:
    NodoLista* cabeza;
    int cantidad;

public:
    ListaADT() : cabeza(nullptr), cantidad(0) {}

    ~ListaADT() {
        limpiar();
    }

    bool estaVacia() const {
        return cabeza == nullptr;
    }

    int tamano() const {
        return cantidad;
    }

    void insertarFinal(int v) {
        NodoLista* nuevo = new NodoLista(v);
        if (estaVacia()) {
            cabeza = nuevo;
        } else {
            NodoLista* act = cabeza;
            while (act->siguiente != nullptr) {
                act = act->siguiente;
            }
            act->siguiente = nuevo;
        }
        cantidad++;
    }

    void limpiar() {
        while (cabeza != nullptr) {
            NodoLista* temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
        }
        cantidad = 0;
    }

    void mostrar(Vertice* arregloVertices, int numNodos) const {
        if (estaVacia()) {
            cout << "Lista ADT vacia.\n";
            return;
        }
        NodoLista* act = cabeza;
        while (act != nullptr) {
            string nom = (arregloVertices != nullptr && act->vertice < numNodos)
                             ? arregloVertices[act->vertice].etiqueta
                             : "Vertice";
            cout << "[" << act->vertice << ": " << nom << "]";
            if (act->siguiente != nullptr) cout << " -> ";
            act = act->siguiente;
        }
        cout << "\n";
    }

    void escribirTXT(ofstream& out) const {
        out << cantidad << "\n";
        NodoLista* act = cabeza;
        while (act != nullptr) {
            out << act->vertice;
            if (act->siguiente != nullptr) out << " ";
            act = act->siguiente;
        }
        if (cantidad > 0) out << "\n";
    }
};

class SistemaGrafoTXT {
private:
    int numNodos;
    int matriz[10][10];
    Vertice verticeBase;
    Vertice* arregloVertices;
    ListaADT listaRuta;

public:
    SistemaGrafoTXT() : numNodos(5), arregloVertices(nullptr) {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                matriz[i][j] = (i == j) ? 0 : 9999;
            }
        }
        arregloVertices = new Vertice[numNodos];
        arregloVertices[0] = Vertice(0, "Casa", 0);
        arregloVertices[1] = Vertice(1, "Metro Pantitlan", 15);
        arregloVertices[2] = Vertice(2, "Metro Tepalcates", 25);
        arregloVertices[3] = Vertice(3, "Metrobus UPIICSA", 33);
        arregloVertices[4] = Vertice(4, "UPIICSA", 38);

        matriz[0][1] = 15;
        matriz[1][0] = 15;
        matriz[1][2] = 10;
        matriz[2][3] = 8;
        matriz[3][4] = 5;
        matriz[0][2] = 30;
        matriz[2][4] = 20;

        verticeBase = arregloVertices[0];
        calcularDijkstra(0, 4);
    }

    ~SistemaGrafoTXT() {
        if (arregloVertices != nullptr) {
            delete[] arregloVertices;
            arregloVertices = nullptr;
        }
        listaRuta.limpiar();
    }

    void capturarGrafo() {
        cout << "Cantidad de nodos (2 a 10): ";
        int n;
        if (!(cin >> n) || n < 2 || n > 10) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Cantidad invalida.\n";
            return;
        }
        numNodos = n;
        if (arregloVertices != nullptr) {
            delete[] arregloVertices;
        }
        arregloVertices = new Vertice[numNodos];

        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                matriz[i][j] = (i == j) ? 0 : 9999;
            }
        }

        cin.ignore(10000, '\n');
        for (int i = 0; i < numNodos; i++) {
            string etq;
            cout << "Nombre del vertice " << i << ": ";
            getline(cin, etq);
            if (etq.empty()) etq = "Vertice " + to_string(i);
            arregloVertices[i] = Vertice(i, etq, 9999);
        }
        verticeBase = arregloVertices[0];

        int aristas;
        cout << "Numero de conexiones: ";
        if (!(cin >> aristas) || aristas < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }
        int tipo;
        cout << "Tipo (1 = Grafo no dirigido, 2 = Digrafo): ";
        cin >> tipo;
        for (int a = 0; a < aristas; a++) {
            int u, v, w;
            cout << "Conexion " << a + 1 << " (origen destino costo): ";
            cin >> u >> v >> w;
            if (u >= 0 && u < numNodos && v >= 0 && v < numNodos && w >= 0) {
                matriz[u][v] = w;
                if (tipo == 1) matriz[v][u] = w;
            }
        }
        listaRuta.limpiar();
        cout << "Grafo configurado.\n";
    }

    void calcularDijkstra(int origen, int destino) {
        if (origen < 0 || origen >= numNodos || destino < 0 || destino >= numNodos) {
            cout << "Vertices fuera de rango.\n";
            return;
        }
        int dist[10];
        int padre[10];
        bool visitado[10];

        for (int i = 0; i < numNodos; i++) {
            dist[i] = 9999;
            padre[i] = -1;
            visitado[i] = false;
        }
        dist[origen] = 0;

        for (int count = 0; count < numNodos - 1; count++) {
            int u = -1;
            int minDist = 9999;
            for (int i = 0; i < numNodos; i++) {
                if (!visitado[i] && dist[i] < minDist) {
                    minDist = dist[i];
                    u = i;
                }
            }
            if (u == -1) break;
            visitado[u] = true;

            for (int v = 0; v < numNodos; v++) {
                if (!visitado[v] && matriz[u][v] < 9999 &&
                    dist[u] + matriz[u][v] < dist[v]) {
                    dist[v] = dist[u] + matriz[u][v];
                    padre[v] = u;
                }
            }
        }

        for (int i = 0; i < numNodos; i++) {
            arregloVertices[i].distanciaMinima = dist[i];
        }
        verticeBase = arregloVertices[destino];

        listaRuta.limpiar();
        if (dist[destino] == 9999) {
            cout << "No existe camino entre esos vertices.\n";
            return;
        }

        int pilaTemp[10];
        int tope = 0;
        int actual = destino;
        while (actual != -1) {
            pilaTemp[tope++] = actual;
            actual = padre[actual];
        }
        for (int i = tope - 1; i >= 0; i--) {
            listaRuta.insertarFinal(pilaTemp[i]);
        }

        cout << "Ruta optima en Lista ADT (Costo: " << dist[destino] << "):\n";
        listaRuta.mostrar(arregloVertices, numNodos);
    }

    void mostrarTodo() const {
        cout << "\n--- ESTADO EN MEMORIA (TXT) ---\n";
        cout << "Variable numNodos: " << numNodos << "\n";
        cout << "Matriz de Adyacencia:\n";
        for (int i = 0; i < numNodos; i++) {
            for (int j = 0; j < numNodos; j++) {
                if (matriz[i][j] == 9999) cout << "INF\t";
                else cout << matriz[i][j] << "\t";
            }
            cout << "\n";
        }
        cout << "Objeto individual (verticeBase): [" << verticeBase.indice << "] "
             << verticeBase.etiqueta << " (Distancia: " << verticeBase.distanciaMinima << ")\n";
        cout << "Arreglo dinamico de objetos Vertice:\n";
        if (arregloVertices != nullptr) {
            for (int i = 0; i < numNodos; i++) {
                cout << "  [" << arregloVertices[i].indice << "] " << arregloVertices[i].etiqueta
                     << " -> Distancia minima: " << arregloVertices[i].distanciaMinima << "\n";
            }
        }
        cout << "ADT Lista (ruta optima): ";
        listaRuta.mostrar(arregloVertices, numNodos);
    }

    void guardarTXT(const string& archivo) const {
        ofstream out(archivo.c_str(), ios::out | ios::trunc);
        if (!out.is_open()) {
            cout << "Error: no se pudo abrir o crear " << archivo << ".\n";
            return;
        }

        out << "NUM_NODOS\n" << numNodos << "\n";

        out << "MATRIZ\n";
        for (int i = 0; i < numNodos; i++) {
            for (int j = 0; j < numNodos; j++) {
                out << matriz[i][j];
                if (j < numNodos - 1) out << " ";
            }
            out << "\n";
        }

        out << "VERTICE_BASE\n";
        out << verticeBase.indice << "\n";
        out << verticeBase.etiqueta << "\n";
        out << verticeBase.distanciaMinima << "\n";

        out << "ARREGLO_VERTICES\n";
        out << numNodos << "\n";
        if (arregloVertices != nullptr) {
            for (int i = 0; i < numNodos; i++) {
                out << arregloVertices[i].indice << "\n";
                out << arregloVertices[i].etiqueta << "\n";
                out << arregloVertices[i].distanciaMinima << "\n";
            }
        }

        out << "LISTA_ADT\n";
        listaRuta.escribirTXT(out);

        out.flush();
        bool ok = out.good();
        out.close();

        if (ok) {
            cout << "Archivo TXT guardado correctamente en: " << archivo << "\n";
        } else {
            cout << "Error de escritura al guardar TXT.\n";
        }
    }

    void cargarTXT(const string& archivo) {
        ifstream in(archivo.c_str());
        if (!in.is_open()) {
            cout << "Error: no existe el archivo " << archivo << ".\n";
            return;
        }

        if (arregloVertices != nullptr) {
            delete[] arregloVertices;
            arregloVertices = nullptr;
        }
        listaRuta.limpiar();

        string seccion;
        while (getline(in, seccion)) {
            if (seccion.empty()) continue;

            if (seccion == "NUM_NODOS") {
                string linea;
                getline(in, linea);
                numNodos = stoi(linea);
            } else if (seccion == "MATRIZ") {
                for (int i = 0; i < numNodos; i++) {
                    string linea;
                    getline(in, linea);
                    stringstream ss(linea);
                    for (int j = 0; j < numNodos; j++) {
                        ss >> matriz[i][j];
                    }
                }
            } else if (seccion == "VERTICE_BASE") {
                string idxStr, etq, distStr;
                getline(in, idxStr);
                getline(in, etq);
                getline(in, distStr);
                verticeBase = Vertice(stoi(idxStr), etq, stoi(distStr));
            } else if (seccion == "ARREGLO_VERTICES") {
                string totStr;
                getline(in, totStr);
                int tot = stoi(totStr);
                if (tot > 0) {
                    arregloVertices = new Vertice[tot];
                    for (int i = 0; i < tot; i++) {
                        string idxStr, etq, distStr;
                        getline(in, idxStr);
                        getline(in, etq);
                        getline(in, distStr);
                        arregloVertices[i] = Vertice(stoi(idxStr), etq, stoi(distStr));
                    }
                }
            } else if (seccion == "LISTA_ADT") {
                string cantStr;
                getline(in, cantStr);
                int cant = stoi(cantStr);
                if (cant > 0) {
                    string lineaNodos;
                    getline(in, lineaNodos);
                    stringstream ss(lineaNodos);
                    for (int i = 0; i < cant; i++) {
                        int v;
                        if (ss >> v) {
                            listaRuta.insertarFinal(v);
                        }
                    }
                }
            }
        }
        in.close();
        cout << "Archivo TXT cargado exitosamente desde " << archivo << ".\n";
    }
};

int main() {
    SistemaGrafoTXT sistema;
    int opcion = 0;

    do {
        cout << "\n=== PROGRAMA 2: GRAFOS Y DIJKSTRA EN TXT ===\n";
        cout << "1. Capturar grafo/digrafo\n";
        cout << "2. Calcular ruta mas corta (Dijkstra)\n";
        cout << "3. Mostrar variables, matriz, objetos y Lista ADT\n";
        cout << "4. Guardar en archivo TXT (red_grafo.txt)\n";
        cout << "5. Cargar desde archivo TXT (red_grafo.txt)\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (opcion) {
            case 1:
                sistema.capturarGrafo();
                break;
            case 2: {
                int o, d;
                cout << "Vertice origen: ";
                cin >> o;
                cout << "Vertice destino: ";
                cin >> d;
                sistema.calcularDijkstra(o, d);
                break;
            }
            case 3:
                sistema.mostrarTodo();
                break;
            case 4:
                sistema.guardarTXT("red_grafo.txt");
                break;
            case 5:
                sistema.cargarTXT("red_grafo.txt");
                break;
            case 0:
                cout << "Saliendo del programa TXT.\n";
                break;
            default:
                cout << "Opcion no valida.\n";
        }
    } while (opcion != 0);

    return 0;
}