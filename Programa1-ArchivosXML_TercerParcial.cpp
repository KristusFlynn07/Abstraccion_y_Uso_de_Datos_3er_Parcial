#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

class NodoInfo {
public:
    int id;
    string nombre;
    int costoAcumulado;

    NodoInfo() : id(0), nombre("Sin_Nombre"), costoAcumulado(9999) {}
    NodoInfo(int i, string n, int c) : id(i), nombre(n), costoAcumulado(c) {}
};

class NodoPila {
public:
    int vertice;
    NodoPila* siguiente;
    NodoPila(int v) : vertice(v), siguiente(nullptr) {}
};

class PilaADT {
private:
    NodoPila* tope;
    int cantidad;

public:
    PilaADT() : tope(nullptr), cantidad(0) {}

    ~PilaADT() {
        limpiar();
    }

    bool estaVacia() const {
        return tope == nullptr;
    }

    int tamano() const {
        return cantidad;
    }

    void push(int v) {
        NodoPila* nuevo = new NodoPila(v);
        nuevo->siguiente = tope;
        tope = nuevo;
        cantidad++;
    }

    int pop() {
        if (estaVacia()) return -1;
        NodoPila* temp = tope;
        int val = temp->vertice;
        tope = tope->siguiente;
        delete temp;
        cantidad--;
        return val;
    }

    void limpiar() {
        while (!estaVacia()) {
            pop();
        }
    }

    void mostrar(NodoInfo* arregloNodos, int numNodos) const {
        if (estaVacia()) {
            cout << "Pila ADT vacia.\n";
            return;
        }
        NodoPila* act = tope;
        while (act != nullptr) {
            string nom = (arregloNodos != nullptr && act->vertice < numNodos)
                             ? arregloNodos[act->vertice].nombre
                             : "Nodo";
            cout << "[" << act->vertice << ": " << nom << "]";
            if (act->siguiente != nullptr) cout << " -> ";
            act = act->siguiente;
        }
        cout << "\n";
    }

    void escribirXML(ofstream& out) const {
        out << "  <PilaADT total=\"" << cantidad << "\">\n";
        int* temp = nullptr;
        if (cantidad > 0) {
            temp = new int[cantidad];
            NodoPila* act = tope;
            int idx = 0;
            while (act != nullptr) {
                temp[idx++] = act->vertice;
                act = act->siguiente;
            }
            for (int i = cantidad - 1; i >= 0; i--) {
                out << "    <Elemento>" << temp[i] << "</Elemento>\n";
            }
            delete[] temp;
        }
        out << "  </PilaADT>\n";
    }
};

class SistemaGrafoXML {
private:
    int numNodos;
    int matriz[10][10];
    NodoInfo nodoPrincipal;
    NodoInfo* arregloNodos;
    PilaADT pilaRuta;

    string limpiarEspacios(const string& s) const {
        size_t inicio = s.find_first_not_of(" \t\r\n");
        if (inicio == string::npos) return "";
        size_t fin = s.find_last_not_of(" \t\r\n");
        return s.substr(inicio, fin - inicio + 1);
    }

    string extraerContenidoTag(const string& linea) const {
        size_t p1 = linea.find('>');
        size_t p2 = linea.find("</");
        if (p1 == string::npos || p2 == string::npos || p2 <= p1) return "";
        return linea.substr(p1 + 1, p2 - p1 - 1);
    }

    int extraerTotalAtributo(const string& linea) const {
        size_t pos = linea.find("total=\"");
        if (pos == string::npos) return 0;
        pos += 7;
        size_t fin = linea.find('"', pos);
        if (fin == string::npos) return 0;
        return stoi(linea.substr(pos, fin - pos));
    }

public:
    SistemaGrafoXML() : numNodos(5), arregloNodos(nullptr) {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                matriz[i][j] = (i == j) ? 0 : 9999;
            }
        }
        arregloNodos = new NodoInfo[numNodos];
        arregloNodos[0] = NodoInfo(0, "Casa", 0);
        arregloNodos[1] = NodoInfo(1, "Metro_Pantitlan", 15);
        arregloNodos[2] = NodoInfo(2, "Metro_Tepalcates", 25);
        arregloNodos[3] = NodoInfo(3, "Metrobus_Upiicsa", 33);
        arregloNodos[4] = NodoInfo(4, "UPIICSA", 38);

        matriz[0][1] = 15;
        matriz[1][0] = 15;
        matriz[1][2] = 10;
        matriz[2][3] = 8;
        matriz[3][4] = 5;
        matriz[0][2] = 30;
        matriz[2][4] = 20;

        nodoPrincipal = arregloNodos[0];
        calcularDijkstra(0, 4);
    }

    ~SistemaGrafoXML() {
        if (arregloNodos != nullptr) {
            delete[] arregloNodos;
            arregloNodos = nullptr;
        }
        pilaRuta.limpiar();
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
        if (arregloNodos != nullptr) {
            delete[] arregloNodos;
        }
        arregloNodos = new NodoInfo[numNodos];

        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                matriz[i][j] = (i == j) ? 0 : 9999;
            }
        }

        cin.ignore(10000, '\n');
        for (int i = 0; i < numNodos; i++) {
            string nom;
            cout << "Nombre del nodo " << i << ": ";
            getline(cin, nom);
            if (nom.empty()) nom = "Nodo_" + to_string(i);
            for (size_t k = 0; k < nom.size(); k++) {
                if (nom[k] == '<' || nom[k] == '>') nom[k] = '_';
            }
            arregloNodos[i] = NodoInfo(i, nom, 9999);
        }
        nodoPrincipal = arregloNodos[0];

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
        pilaRuta.limpiar();
        cout << "Grafo configurado.\n";
    }

    void calcularDijkstra(int origen, int destino) {
        if (origen < 0 || origen >= numNodos || destino < 0 || destino >= numNodos) {
            cout << "Nodos fuera de rango.\n";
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
            arregloNodos[i].costoAcumulado = dist[i];
        }
        nodoPrincipal = arregloNodos[destino];

        pilaRuta.limpiar();
        if (dist[destino] == 9999) {
            cout << "No hay ruta disponible.\n";
            return;
        }

        int actual = destino;
        while (actual != -1) {
            pilaRuta.push(actual);
            actual = padre[actual];
        }
        cout << "Ruta optima almacenada en Pila ADT (Costo: " << dist[destino] << "):\n";
        pilaRuta.mostrar(arregloNodos, numNodos);
    }

    void mostrarTodo() const {
        cout << "\n--- ESTADO EN MEMORIA (XML) ---\n";
        cout << "Variable numNodos: " << numNodos << "\n";
        cout << "Matriz de Adyacencia:\n";
        for (int i = 0; i < numNodos; i++) {
            for (int j = 0; j < numNodos; j++) {
                if (matriz[i][j] == 9999) cout << "INF\t";
                else cout << matriz[i][j] << "\t";
            }
            cout << "\n";
        }
        cout << "Objeto individual (nodoPrincipal): [" << nodoPrincipal.id << "] "
             << nodoPrincipal.nombre << " (Costo: " << nodoPrincipal.costoAcumulado << ")\n";
        cout << "Arreglo dinamico de objetos NodoInfo:\n";
        if (arregloNodos != nullptr) {
            for (int i = 0; i < numNodos; i++) {
                cout << "  [" << arregloNodos[i].id << "] " << arregloNodos[i].nombre
                     << " -> Costo acumulado: " << arregloNodos[i].costoAcumulado << "\n";
            }
        }
        cout << "ADT Pila (tope = origen): ";
        pilaRuta.mostrar(arregloNodos, numNodos);
    }

    void guardarXML(const string& archivo) const {
        ofstream out(archivo.c_str(), ios::out | ios::trunc);
        if (!out.is_open()) {
            cout << "Error: no se pudo abrir o crear " << archivo << ".\n";
            return;
        }

        out << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
        out << "<RedGrafo>\n";
        out << "  <NumNodos>" << numNodos << "</NumNodos>\n";

        out << "  <Matriz>\n";
        for (int i = 0; i < numNodos; i++) {
            out << "    <Fila>";
            for (int j = 0; j < numNodos; j++) {
                out << matriz[i][j];
                if (j < numNodos - 1) out << " ";
            }
            out << "</Fila>\n";
        }
        out << "  </Matriz>\n";

        out << "  <NodoPrincipal>\n";
        out << "    <Id>" << nodoPrincipal.id << "</Id>\n";
        out << "    <Nombre>" << nodoPrincipal.nombre << "</Nombre>\n";
        out << "    <CostoAcumulado>" << nodoPrincipal.costoAcumulado << "</CostoAcumulado>\n";
        out << "  </NodoPrincipal>\n";

        out << "  <ArregloNodos total=\"" << numNodos << "\">\n";
        if (arregloNodos != nullptr) {
            for (int i = 0; i < numNodos; i++) {
                out << "    <Nodo>\n";
                out << "      <Id>" << arregloNodos[i].id << "</Id>\n";
                out << "      <Nombre>" << arregloNodos[i].nombre << "</Nombre>\n";
                out << "      <CostoAcumulado>" << arregloNodos[i].costoAcumulado << "</CostoAcumulado>\n";
                out << "    </Nodo>\n";
            }
        }
        out << "  </ArregloNodos>\n";

        pilaRuta.escribirXML(out);

        out << "</RedGrafo>\n";
        out.flush();
        bool ok = out.good();
        out.close();

        if (ok) {
            cout << "Archivo XML guardado correctamente en: " << archivo << "\n";
        } else {
            cout << "Error de escritura al guardar XML.\n";
        }
    }

    void cargarXML(const string& archivo) {
        ifstream in(archivo.c_str());
        if (!in.is_open()) {
            cout << "Error: no se encontro " << archivo << ".\n";
            return;
        }

        if (arregloNodos != nullptr) {
            delete[] arregloNodos;
            arregloNodos = nullptr;
        }
        pilaRuta.limpiar();

        string linea;
        int filaMatriz = 0;
        int idxNodo = 0;
        bool enPrincipal = false;
        bool enNodoArreglo = false;
        int tempId = 0;
        string tempNombre;
        int tempCosto = 9999;

        while (getline(in, linea)) {
            string l = limpiarEspacios(linea);
            if (l.empty()) continue;

            if (l.find("<NumNodos>") == 0) {
                numNodos = stoi(extraerContenidoTag(l));
            } else if (l.find("<Fila>") == 0) {
                string datos = extraerContenidoTag(l);
                stringstream ss(datos);
                for (int j = 0; j < numNodos; j++) {
                    ss >> matriz[filaMatriz][j];
                }
                filaMatriz++;
            } else if (l == "<NodoPrincipal>") {
                enPrincipal = true;
            } else if (l == "</NodoPrincipal>") {
                nodoPrincipal = NodoInfo(tempId, tempNombre, tempCosto);
                enPrincipal = false;
            } else if (l.find("<ArregloNodos") == 0) {
                int tot = extraerTotalAtributo(l);
                if (tot > 0) {
                    arregloNodos = new NodoInfo[tot];
                }
                idxNodo = 0;
            } else if (l == "<Nodo>") {
                enNodoArreglo = true;
            } else if (l == "</Nodo>") {
                if (arregloNodos != nullptr && idxNodo < numNodos) {
                    arregloNodos[idxNodo++] = NodoInfo(tempId, tempNombre, tempCosto);
                }
                enNodoArreglo = false;
            } else if ((enPrincipal || enNodoArreglo) && l.find("<Id>") == 0) {
                tempId = stoi(extraerContenidoTag(l));
            } else if ((enPrincipal || enNodoArreglo) && l.find("<Nombre>") == 0) {
                tempNombre = extraerContenidoTag(l);
            } else if ((enPrincipal || enNodoArreglo) && l.find("<CostoAcumulado>") == 0) {
                tempCosto = stoi(extraerContenidoTag(l));
            } else if (l.find("<Elemento>") == 0) {
                pilaRuta.push(stoi(extraerContenidoTag(l)));
            }
        }
        in.close();
        cout << "Archivo XML cargado exitosamente desde " << archivo << ".\n";
    }
};

int main() {
    SistemaGrafoXML sistema;
    int opcion = 0;

    do {
        cout << "\n=== PROGRAMA 1: GRAFOS Y DIJKSTRA EN XML ===\n";
        cout << "1. Capturar grafo/digrafo\n";
        cout << "2. Calcular ruta mas corta (Dijkstra)\n";
        cout << "3. Mostrar variables, matriz, objetos y Pila ADT\n";
        cout << "4. Guardar en archivo XML (red_grafo.xml)\n";
        cout << "5. Cargar desde archivo XML (red_grafo.xml)\n";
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
                cout << "Nodo origen: ";
                cin >> o;
                cout << "Nodo destino: ";
                cin >> d;
                sistema.calcularDijkstra(o, d);
                break;
            }
            case 3:
                sistema.mostrarTodo();
                break;
            case 4:
                sistema.guardarXML("red_grafo.xml");
                break;
            case 5:
                sistema.cargarXML("red_grafo.xml");
                break;
            case 0:
                cout << "Saliendo del programa XML.\n";
                break;
            default:
                cout << "Opcion no valida.\n";
        }
    } while (opcion != 0);

    return 0;
}