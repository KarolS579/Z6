#include <iostream>
#include "Measurement.h"
#include "EnergyTree.h"
#include "FileHandler.h"
#include "DataAnalyzer.h"

int main() {
    EnergyTree tree;
    FileHandler fh;
    DataAnalyzer analyzer;
    int choice;

    do {
        std::cout << "\n1. Wczytaj CSV\n2. Zapisz Binarnie\n3. Wczytaj Binarnie\n4. Analiza\n0. Wyjscie\nWybor: ";
        std::cin >> choice;

        if (choice == 1) fh.loadCSV("Chart Export.csv", tree);
        if (choice == 2) fh.saveToBinary("data.bin", tree);
        if (choice == 3) { tree = EnergyTree(); fh.loadFromBinary("data.bin", tree); }
        if (choice == 4) {
            auto data = tree.getLinearData();
            if (data.empty()) continue;
            // Tutaj możesz dodać zakresy dat
            analyzer.calculate(data, 0, 9999999999, [](const Measurement& m) { return m.production; }, "Produkcja");
        }
    } while (choice != 0);

    return 0;
}