#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

class Tramo {
public:
    string origen;
    string destino;
    int costo;

    Tramo() : origen("Sin_Origen"), destino("Sin_Destino"), costo(0) {}
    Tramo(string o, string d, int c) : origen(o), destino(d), costo(c) {}

    string aCSV() const {
        return origen + "," + destino + "," + to_string(costo);
    }
};

class NodoCola {
public:
    int vertice;
    NodoCola* siguiente;
    NodoCola(int v) : vertice(v), siguiente(nullptr) {}
};

class ColaADT {
private:
    NodoCola* frente;
    NodoCola* finalCola;
    int cantidad;

public:
    ColaADT() : frente(nullptr), finalCola(nullptr), cantidad(0) {}

    ~ColaADT() {
        limpiar();
    }

    bool estaVacia() const {
        return frente == nullptr;
    }

    int tamano() const {
        return cantidad;
    }

    void encolar(int v) {
        NodoCola* nuevo = new NodoCola(v);
        if (estaVacia()) {
            frente = nuevo;
            finalCola = nuevo;
        } else {
            finalCola->siguiente = nuevo;
            finalCola = nuevo;
        }
        cantidad++;
    }

    int desencolar() {
        if (estaVacia()) return -1;
        NodoCola* temp = frente;
        int val = temp->vertice;
        frente = frente->siguiente;
        if (frente == nullptr) finalCola = nullptr;
        delete temp;
        cantidad--;
        return val;
    }

    void limpiar() {
        while (!estaVacia()) {
            desencolar();
        }
    }

    void mostrar(string nombres[]) const {
        if (estaVacia()) {
            cout << "Cola ADT vacia.\n";
            return;
        }
        NodoCola* act = frente;
        while (act != nullptr) {
            cout << "[" << act->vertice << ": " << nombres[act->vertice] << "]";
            if (act->siguiente != nullptr) cout << " -> ";
            act = act->siguiente;
        }
        cout << "\n";
    }

    string serializarCSV() const {
        string res = to_string(cantidad);
        NodoCola* act = frente;
        while (act != nullptr) {
            res += "," + to_string(act->vertice);
            act = act->siguiente;
        }
        return res;
    }
};

class SistemaGrafoCSV {
private:
    int numNodos;
    int matriz[10][10];
    string nombres[10];
    Tramo tramoDestacado;
    Tramo* arregloTramos;
    int totalTramos;
    ColaADT rutaOptima;

    void reconstruirTramosDesdeMatriz() {
        if (arregloTramos != nullptr) {
            delete[] arregloTramos;
            arregloTramos = nullptr;
        }
        totalTramos = 0;
        for (int i = 0; i < numNodos; i++) {
            for (int j = 0; j < numNodos; j++) {
                if (i != j && matriz[i][j] < 9999) {
                    totalTramos++;
                }
            }
        }
        if (totalTramos > 0) {
            arregloTramos = new Tramo[totalTramos];
            int idx = 0;
            for (int i = 0; i < numNodos; i++) {
                for (int j = 0; j < numNodos; j++) {
                    if (i != j && matriz[i][j] < 9999) {
                        arregloTramos[idx++] = Tramo(nombres[i], nombres[j], matriz[i][j]);
                    }
                }
            }
            tramoDestacado = arregloTramos[0];
        } else {
            tramoDestacado = Tramo();
        }
    }

public:
    SistemaGrafoCSV() : numNodos(5), arregloTramos(nullptr), totalTramos(0) {
        for (int i = 0; i < 10; i++) {
            nombres[i] = "Nodo_" + to_string(i);
            for (int j = 0; j < 10; j++) {
                matriz[i][j] = (i == j) ? 0 : 9999;
            }
        }
        nombres[0] = "Casa";
        nombres[1] = "Metro_Pantitlan";
        nombres[2] = "Metro_Tepalcates";
        nombres[3] = "Metrobus_Upiicsa";
        nombres[4] = "UPIICSA";

        matriz[0][1] = 15;
        matriz[1][0] = 15;
        matriz[1][2] = 10;
        matriz[2][3] = 8;
        matriz[3][4] = 5;
        matriz[0][2] = 30;
        matriz[2][4] = 20;

        reconstruirTramosDesdeMatriz();
        calcularDijkstra(0, 4);
    }

    ~SistemaGrafoCSV() {
        if (arregloTramos != nullptr) {
            delete[] arregloTramos;
            arregloTramos = nullptr;
        }
        rutaOptima.limpiar();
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
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                matriz[i][j] = (i == j) ? 0 : 9999;
            }
        }
        cin.ignore(10000, '\n');
        for (int i = 0; i < numNodos; i++) {
            cout << "Nombre del nodo " << i << ": ";
            getline(cin, nombres[i]);
            if (nombres[i].empty()) nombres[i] = "Nodo_" + to_string(i);
            for (size_t k = 0; k < nombres[i].size(); k++) {
                if (nombres[i][k] == ',') nombres[i][k] = '_';
            }
        }
        int aristas;
        cout << "Numero de conexiones (aristas/arcos): ";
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
        rutaOptima.limpiar();
        reconstruirTramosDesdeMatriz();
        cout << "Grafo actualizado correctamente.\n";
    }

    void calcularDijkstra(int origen, int destino) {
        if (origen < 0 || origen >= numNodos || destino < 0 || destino >= numNodos) {
            cout << "Indices de nodo fuera de rango.\n";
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

        rutaOptima.limpiar();
        if (dist[destino] == 9999) {
            cout << "No existe camino entre " << nombres[origen] << " y " << nombres[destino] << ".\n";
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
            rutaOptima.encolar(pilaTemp[i]);
        }

        tramoDestacado = Tramo(nombres[origen], nombres[destino], dist[destino]);
        cout << "Ruta optima encontrada con costo total: " << dist[destino] << "\n";
        rutaOptima.mostrar(nombres);
    }

    void mostrarTodo() const {
        cout << "\n--- ESTADO EN MEMORIA (CSV) ---\n";
        cout << "Variable numNodos: " << numNodos << "\n";
        cout << "Matriz de Adyacencia:\n";
        for (int i = 0; i < numNodos; i++) {
            for (int j = 0; j < numNodos; j++) {
                if (matriz[i][j] == 9999) cout << "INF\t";
                else cout << matriz[i][j] << "\t";
            }
            cout << "\n";
        }
        cout << "Objeto individual (tramoDestacado): "
             << tramoDestacado.origen << " -> " << tramoDestacado.destino
             << " (Costo: " << tramoDestacado.costo << ")\n";
        cout << "Arreglo dinamico de objetos (" << totalTramos << " tramos):\n";
        if (arregloTramos != nullptr) {
            for (int i = 0; i < totalTramos; i++) {
                cout << "  [" << i << "] " << arregloTramos[i].origen << " -> "
                     << arregloTramos[i].destino << " : " << arregloTramos[i].costo << "\n";
            }
        }
        cout << "ADT Cola (ruta optima): ";
        rutaOptima.mostrar(const_cast<string*>(nombres));
    }

    void guardarCSV(const string& archivo) const {
        ofstream out(archivo.c_str(), ios::out | ios::trunc);
        if (!out.is_open()) {
            cout << "Error: no se pudo abrir o crear el archivo " << archivo << ".\n";
            return;
        }

        out << "NUM_NODOS," << numNodos << "\n";

        out << "NOMBRES";
        for (int i = 0; i < numNodos; i++) {
            out << "," << nombres[i];
        }
        out << "\n";

        for (int i = 0; i < numNodos; i++) {
            out << "MATRIZ," << i;
            for (int j = 0; j < numNodos; j++) {
                out << "," << matriz[i][j];
            }
            out << "\n";
        }

        out << "TRAMO_DESTACADO," << tramoDestacado.aCSV() << "\n";
        out << "TOTAL_TRAMOS," << totalTramos << "\n";
        if (arregloTramos != nullptr) {
            for (int i = 0; i < totalTramos; i++) {
                out << "TRAMO_ITEM," << arregloTramos[i].aCSV() << "\n";
            }
        }

        out << "COLA_ADT," << rutaOptima.serializarCSV() << "\n";

        out.flush();
        bool ok = out.good();
        out.close();

        if (ok) {
            cout << "Archivo CSV guardado exitosamente en: " << archivo << "\n";
        } else {
            cout << "Error de escritura al cerrar el archivo CSV.\n";
        }
    }

    void cargarCSV(const string& archivo) {
        ifstream in(archivo.c_str());
        if (!in.is_open()) {
            cout << "Error: no existe o no se puede abrir " << archivo << ".\n";
            return;
        }

        if (arregloTramos != nullptr) {
            delete[] arregloTramos;
            arregloTramos = nullptr;
        }
        totalTramos = 0;
        rutaOptima.limpiar();

        string linea;
        int idxTramo = 0;

        while (getline(in, linea)) {
            if (linea.empty()) continue;
            stringstream ss(linea);
            string etiqueta;
            getline(ss, etiqueta, ',');

            if (etiqueta == "NUM_NODOS") {
                string val;
                if (getline(ss, val, ',')) numNodos = stoi(val);
            } else if (etiqueta == "NOMBRES") {
                for (int i = 0; i < numNodos; i++) {
                    string nom;
                    if (getline(ss, nom, ',')) nombres[i] = nom;
                }
            } else if (etiqueta == "MATRIZ") {
                string filaStr;
                if (getline(ss, filaStr, ',')) {
                    int f = stoi(filaStr);
                    for (int j = 0; j < numNodos; j++) {
                        string pesoStr;
                        if (getline(ss, pesoStr, ',')) {
                            matriz[f][j] = stoi(pesoStr);
                        }
                    }
                }
            } else if (etiqueta == "TRAMO_DESTACADO") {
                string o, d, c;
                getline(ss, o, ',');
                getline(ss, d, ',');
                getline(ss, c, ',');
                tramoDestacado = Tramo(o, d, stoi(c));
            } else if (etiqueta == "TOTAL_TRAMOS") {
                string totStr;
                if (getline(ss, totStr, ',')) {
                    totalTramos = stoi(totStr);
                    if (totalTramos > 0) {
                        arregloTramos = new Tramo[totalTramos];
                    }
                }
            } else if (etiqueta == "TRAMO_ITEM") {
                string o, d, c;
                getline(ss, o, ',');
                getline(ss, d, ',');
                getline(ss, c, ',');
                if (arregloTramos != nullptr && idxTramo < totalTramos) {
                    arregloTramos[idxTramo++] = Tramo(o, d, stoi(c));
                }
            } else if (etiqueta == "COLA_ADT") {
                string cantStr;
                if (getline(ss, cantStr, ',')) {
                    int cant = stoi(cantStr);
                    for (int i = 0; i < cant; i++) {
                        string vStr;
                        if (getline(ss, vStr, ',')) {
                            rutaOptima.encolar(stoi(vStr));
                        }
                    }
                }
            }
        }
        in.close();
        cout << "Datos cargados desde " << archivo << " correctamente.\n";
    }
};

int main() {
    SistemaGrafoCSV sistema;
    int opcion = 0;

    do {
        cout << "\n=== PROGRAMA 11: GRAFOS Y DIJKSTRA EN CSV ===\n";
        cout << "1. Capturar grafo/digrafo\n";
        cout << "2. Calcular ruta mas corta (Dijkstra)\n";
        cout << "3. Mostrar variables, matriz, objetos y Cola ADT\n";
        cout << "4. Guardar en archivo CSV (red_grafo.csv)\n";
        cout << "5. Cargar desde archivo CSV (red_grafo.csv)\n";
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
                sistema.guardarCSV("red_grafo.csv");
                break;
            case 5:
                sistema.cargarCSV("red_grafo.csv");
                break;
            case 0:
                cout << "Saliendo del programa CSV.\n";
                break;
            default:
                cout << "Opcion no valida.\n";
        }
    } while (opcion != 0);

    return 0;
}