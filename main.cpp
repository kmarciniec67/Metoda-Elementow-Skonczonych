#include <iostream>
#include <vector>
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class Node {
public:
    double x, y;
    bool BC;

    // Konstruktor wêz³a
    Node(double x, double y) : x(x), y(y), BC(false) {}
};

class Element {
public:
    int ID[4];
    std::vector<double> Jakobian;
    // Konstruktor elementu, przyjmuj¹cy tablicê/wektor z ID wêz³ów
    Element(const std::vector<int>& nodes) {
        for (int i = 0; i < 4; ++i) {
            ID[i] = nodes[i];
        }
    }
};

class GlobalData {
public:
    double SimulationTime;
    double SimulationStepTime;
    double Conductivity;
    double Alfa;
    double Tot;
    double InitialTemp;
    double Density;
    double SpecificHeat;
    int nN;
    int nE;

    // Konstruktor wczytuj¹cy dane z obiektu JSON
    GlobalData(const json& data) {
        auto& gd = data["GlobalData"];
        SimulationTime = gd["SimulationTime"];
        SimulationStepTime = gd["SimulationStepTime"];
        Conductivity = gd["Conductivity"];
        Alfa = gd["Alfa"];
        Tot = gd["Tot"];
        InitialTemp = gd["InitialTemp"];
        Density = gd["Density"];
        SpecificHeat = gd["SpecificHeat"];
        nN = gd["NodesNumber"];
        nE = gd["ElementsNumber"];
    }
};

class Grid {
public:
    int nN;
    int nE;
    std::vector<Node> nodes;
    std::vector<Element> elements;

    // Konstruktor siatki wczytuj¹cy dane z obiektu JSON
    Grid(const json& data, int nodesCount, int elementsCount)
        : nN(nodesCount), nE(elementsCount)
    {
        nodes.reserve(nN);
        elements.reserve(nE);

        // 1. Inicjalizacja wêz³ów
        for (const auto& node_json : data["Nodes"]) {
            nodes.emplace_back(node_json["x"], node_json["y"]);
        }

        // 2. Inicjalizacja elementów
        for (const auto& elem_json : data["Elements"]) {
            // Pobieramy tablicê do wektora z jsona i przekazujemy do konstruktora Element
            elements.emplace_back(elem_json["nodes"].get<std::vector<int>>());
        }

        // 3. Aplikowanie warunków brzegowych (BC)
        for (const auto& bc_id : data["BC"]) {
            int index = bc_id.get<int>() - 1; // Konwersja na indeks od 0
            if (index >= 0 && index < nodes.size()) {
                nodes[index].BC = true;
            }
        }
    }
};

class ElemUni {
public:
    double dN_dxi[4][4];
    double dN_deta[4][4];
    ElemUni() {
        double pc = 1 / sqrt(3);
        double xi[4] = { -pc, pc, pc, -pc };
        double eta[4] = { -pc, -pc, pc, pc };
        for (int i = 0; i < 4; ++i) {
            // TODO: Wpisz tutaj wzory na pochodne dla ka¿dego z 4 punktów.
            // np. dN_dxi[i][0] = -0.25 * (1.0 - eta[i]); // to jest dN1/dxi
            dN_dxi[i][0] = -0.25 * (1.0 - eta[i]);
            dN_dxi[i][1] = 0.25 * (1.0 - eta[i]);
            dN_dxi[i][2] = 0.25 * (1.0 + eta[i]);
            dN_dxi[i][3] = -0.25 * (1.0 + eta[i]);
            dN_deta[i][0] = -0.25 * (1.0 - xi[i]);
            dN_deta[i][1] = -0.25 * (1.0 + xi[i]);
            dN_deta[i][2] = 0.25 * (1.0 + xi[i]);
            dN_deta[i][3] = 0.25 * (1.0 - xi[i]);
        }
    }

};

int main()
{
    // 1. Odczyt pliku
    std::ifstream file(R"(\\KRYWAN\RedirectedUserFolders\kacmarc4\Pulpit\MES\data_structured.json)");
    if (!file.is_open()) {
        std::cerr << "Blad: Nie udalo sie otworzyc pliku data_structured.json!\n";
        return 1;
    }

    json parsedData;
    file >> parsedData;

    GlobalData globalData(parsedData);
    Grid grid(parsedData, globalData.nN, globalData.nE);

    std::cout << "=== EFEKT PRACY DOMOWEJ ===\n\n";

    // Wyœwietlenie wspó³rzêdnych wêz³ów
    std::cout << "--- Wspolrzedne wezlow ---\n";
    for (size_t i = 0; i < grid.nodes.size(); ++i) {
        std::cout << "Wezel " << (i + 1) << ": "
            << "x = " << grid.nodes[i].x << ", "
            << "y = " << grid.nodes[i].y
            << " (BC: " << grid.nodes[i].BC << ")\n";
    }

    std::cout << "\n";

    // Wyœwietlenie id wêz³ów poszczególnych elementów
    std::cout << "--- ID wezlow poszczegolnych elementow ---\n";
    for (size_t i = 0; i < grid.elements.size(); ++i) {
        std::cout << "Element " << (i + 1) << " -> wezly: [";

        // Pêtla wewnêtrzna po tablicy ID wewn¹trz elementu
        for (int j = 0; j < 4; ++j) {
            std::cout << grid.elements[i].ID[j];
            if (j < 3) std::cout << ", "; // przecinek miêdzy numerami wêz³ów, ale nie na koñcu
        }
        std::cout << "]\n";
    }
    return 0;
}

