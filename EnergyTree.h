#pragma once
#include "Measurement.h"
#include <map>
#include <vector>
#include <memory>

class EnergyTree {
public:
    // Rok -> Miesiac -> Dzien -> Cwiartka -> Rekordy
    std::map<int, std::map<int, std::map<int, std::map<int, std::vector<std::shared_ptr<Measurement>>>>>> root;

    void add(std::shared_ptr<Measurement> m) {
        if (m) {
            root[m->year][m->month][m->day][m->getQuarter()].push_back(m);
        }
    }

    std::vector<std::shared_ptr<Measurement>> getLinearData() {
        std::vector<std::shared_ptr<Measurement>> flat;
        // Poni¿sza pêtla wymaga standardu C++17 w ustawieniach projektu!
        for (auto const& [y, months] : root)
            for (auto const& [m, days] : months)
                for (auto const& [d, quarters] : days)
                    for (auto const& [q, measurements] : quarters)
                        for (auto const& record : measurements)
                            flat.push_back(record);
        return flat;
    }
};