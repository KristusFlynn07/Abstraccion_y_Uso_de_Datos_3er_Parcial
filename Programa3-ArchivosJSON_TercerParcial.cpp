#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>

class ElementoJSON {
private:
    int id;
    std::string etiqueta;

public:
    ElementoJSON(int i = 0, const std::string& e = "") : id(i), etiqueta(e) {}
    int getId() const { return id; }
    std::string getEtiqueta() const { return etiqueta; }
};

class ColaJSON {
private:
    std::vector<int> datos;

public:
    void enqueue(int val) { datos.push_back(val); }

    bool dequeue(int& eliminado) {
        if (datos.empty()) return false;
        eliminado = datos.front();
        datos.erase(datos.begin());
        return true;
    }

    std::vector<int> getDatos() const { return datos; }
    void setDatos(const std::vector<int>& v) { datos = v; }
};

class ArchivoJSON {
private:
    std::string archivo;

    static std::string escapar(const std::string& texto) {
        std::string r;
        for (char c : texto) {
            if (c == '\"') r += "\\\"";
            else if (c == '\\') r += "\\\\";
            else r += c;
        }
        return r;
    }

    static std::vector<int> extraerEnteros(const std::string& raw) {
        std::vector<int> nums;
        std::string act;
        for (char c : raw) {
            if ((c >= '0' && c <= '9') || c == '-') act += c;
            else if (!act.empty()) {
                nums.push_back(std::stoi(act));
                act.clear();
            }
        }
        if (!act.empty()) nums.push_back(std::stoi(act));
        return nums;
    }

    static std::vector<std::string> extraerCadenas(const std::string& raw) {
        std::vector<std::string> strs;
        size_t i = 0;
        while (i < raw.size()) {
            if (raw[i] == '\"') {
                ++i;
                std::string s;
                while (i < raw.size() && raw[i] != '\"') {
                    if (raw[i] == '\\' && i + 1 < raw.size()) ++i;
                    s += raw[i++];
                }
                strs.push_back(s);
            }
            ++i;
        }
        return strs;
    }

public:
    explicit ArchivoJSON(const std::string& nombreArchivo) : archivo(nombreArchivo) {}
    std::string getArchivo() const { return archivo; }

    bool escribir(
        int variableBasica,
        const std::vector<std::string>& arregloBasico,
        const ElementoJSON& objetoVariable,
        const std::vector<ElementoJSON>& arregloObjetos,
        const ColaJSON& cola
    ) const {
        std::ofstream out(archivo.c_str());
        if (!out.is_open()) {
            std::cerr << "Error al abrir '" << archivo << "' para escribir.\n";
            return false;
        }

        out << "{\n";
        out << "  \"variable_basica\": " << variableBasica << ",\n";

        out << "  \"arreglo_basico\": [";
        for (size_t i = 0; i < arregloBasico.size(); ++i) {
            out << "\"" << escapar(arregloBasico[i]) << "\"";
            if (i + 1 < arregloBasico.size()) out << ", ";
        }
        out << "],\n";

        out << "  \"objeto_variable\": {\"id\": " << objetoVariable.getId()
            << ", \"etiqueta\": \"" << escapar(objetoVariable.getEtiqueta()) << "\"},\n";

        out << "  \"objeto_arreglo\": [";
        for (size_t i = 0; i < arregloObjetos.size(); ++i) {
            out << "{\"id\": " << arregloObjetos[i].getId()
                << ", \"etiqueta\": \"" << escapar(arregloObjetos[i].getEtiqueta()) << "\"}";
            if (i + 1 < arregloObjetos.size()) out << ", ";
        }
        out << "],\n";

        std::vector<int> c = cola.getDatos();
        out << "  \"adt_cola\": [";
        for (size_t i = 0; i < c.size(); ++i) {
            out << c[i];
            if (i + 1 < c.size()) out << ", ";
        }
        out << "]\n";
        out << "}\n";
        out.close();
        return true;
    }

    bool leer(
        int& variableBasica,
        std::vector<std::string>& arregloBasico,
        ElementoJSON& objetoVariable,
        std::vector<ElementoJSON>& arregloObjetos,
        ColaJSON& cola
    ) const {
        std::ifstream in(archivo.c_str());
        if (!in.is_open()) {
            std::cerr << "Error al abrir '" << archivo << "' para leer.\n";
            return false;
        }

        arregloBasico.clear();
        arregloObjetos.clear();

        std::string linea;
        while (std::getline(in, linea)) {
            size_t dp = linea.find(':');
            std::string val = (dp != std::string::npos) ? linea.substr(dp + 1) : "";

            if (linea.find("\"variable_basica\"") != std::string::npos) {
                std::vector<int> v = extraerEnteros(val);
                if (!v.empty()) variableBasica = v[0];
            } else if (linea.find("\"arreglo_basico\"") != std::string::npos) {
                arregloBasico = extraerCadenas(val);
            } else if (linea.find("\"objeto_variable\"") != std::string::npos) {
                std::vector<int> ids = extraerEnteros(val);
                std::vector<std::string> txts = extraerCadenas(val);
                objetoVariable = ElementoJSON(ids.empty() ? 0 : ids[0], txts.size() >= 2 ? txts[1] : "");
            } else if (linea.find("\"objeto_arreglo\"") != std::string::npos) {
                size_t pos = 0;
                while ((pos = val.find('{', pos)) != std::string::npos) {
                    size_t fin = val.find('}', pos);
                    if (fin == std::string::npos) break;
                    std::string obj = val.substr(pos, fin - pos + 1);
                    std::vector<int> ids = extraerEnteros(obj);
                    std::vector<std::string> txts = extraerCadenas(obj);
                    arregloObjetos.push_back(ElementoJSON(ids.empty() ? 0 : ids[0], txts.size() >= 2 ? txts[1] : ""));
                    pos = fin + 1;
                }
            } else if (linea.find("\"adt_cola\"") != std::string::npos) {
                cola.setDatos(extraerEnteros(val));
            }
        }
        in.close();
        return true;
    }
};

void limpiarEntrada3() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    ArchivoJSON gestor("codigo3_interactivo.json");
    int variableBasica = 3;
    std::vector<std::string> arregloBasico = {"json", "adt"};
    ElementoJSON objetoVariable(1, "RaizJSON");
    std::vector<ElementoJSON> arregloObjetos = {ElementoJSON(2, "Nodo1")};
    ColaJSON cola;
    cola.enqueue(50);

    int opcion = -1;
    do {
        std::cout << "\n=== MENU PUNTO 3: ARCHIVO JSON (POO) ===\n";
        std::cout << "Archivo actual: " << gestor.getArchivo() << "\n";
        std::cout << "1. Cambiar variable basica y objeto variable\n";
        std::cout << "2. Agregar etiqueta al arreglo basico\n";
        std::cout << "3. Agregar objeto al arreglo de objetos\n";
        std::cout << "4. Enqueue / Dequeue en ADT Cola\n";
        std::cout << "5. Guardar en archivo JSON\n";
        std::cout << "6. Leer desde archivo JSON y mostrar\n";
        std::cout << "0. Salir\n";
        std::cout << "Elige una opcion: ";

        if (!(std::cin >> opcion)) {
            limpiarEntrada3();
            std::cout << "Entrada invalida.\n";
            continue;
        }

        if (opcion == 1) {
            int idObj;
            std::string etiq;
            std::cout << "Nueva variable entera: ";
            std::cin >> variableBasica;
            std::cout << "ID objeto variable: ";
            std::cin >> idObj;
            std::cout << "Etiqueta objeto variable (sin espacios): ";
            std::cin >> etiq;
            objetoVariable = ElementoJSON(idObj, etiq);
        } else if (opcion == 2) {
            std::string pal;
            std::cout << "Etiqueta a agregar (sin espacios): ";
            std::cin >> pal;
            arregloBasico.push_back(pal);
        } else if (opcion == 3) {
            int id;
            std::string etiq;
            std::cout << "ID nuevo objeto: ";
            std::cin >> id;
            std::cout << "Etiqueta nuevo objeto (sin espacios): ";
            std::cin >> etiq;
            arregloObjetos.push_back(ElementoJSON(id, etiq));
        } else if (opcion == 4) {
            int sub;
            std::cout << "1 = Enqueue, 2 = Dequeue: ";
            std::cin >> sub;
            if (sub == 1) {
                int v;
                std::cout << "Valor entero a encolar: ";
                std::cin >> v;
                cola.enqueue(v);
            } else if (sub == 2) {
                int elim;
                if (cola.dequeue(elim)) std::cout << "Desencolado: " << elim << "\n";
                else std::cout << "La cola esta vacia.\n";
            }
        } else if (opcion == 5) {
            if (gestor.escribir(variableBasica, arregloBasico, objetoVariable, arregloObjetos, cola)) {
                std::cout << "Guardado correctamente en '" << gestor.getArchivo() << "'.\n";
            }
        } else if (opcion == 6) {
            if (gestor.leer(variableBasica, arregloBasico, objetoVariable, arregloObjetos, cola)) {
                std::cout << "\n--- DATOS LEIDOS ---\n";
                std::cout << "Variable: " << variableBasica << "\n";
                std::cout << "Arreglo simple: ";
                for (size_t i = 0; i < arregloBasico.size(); ++i) std::cout << arregloBasico[i] << " ";
                std::cout << "\nObjeto variable: [" << objetoVariable.getId() << "] " << objetoVariable.getEtiqueta() << "\n";
                std::cout << "Arreglo de objetos:\n";
                for (size_t i = 0; i < arregloObjetos.size(); ++i) {
                    std::cout << "  - [" << arregloObjetos[i].getId() << "] " << arregloObjetos[i].getEtiqueta() << "\n";
                }
                std::cout << "Elementos en cola: ";
                for (int x : cola.getDatos()) std::cout << x << " ";
                std::cout << "\n";
            }
        }
    } while (opcion != 0);

    return 0;
}