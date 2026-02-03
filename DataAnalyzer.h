#pragma once
#include "EnergyTree.h"
#include <functional>
#include <iostream>
#include <vector>
#include <string>

class DataAnalyzer {
public:
    void calculate(const std::vector<std::shared_ptr<Measurement>>& data,
        long long start, long long end,
        std::function<double(const Measurement&)> getter,
        std::string label) {
        double sum = 0;
        int count = 0;
        for (const auto& m : data) {
            if (m->toMinutes() >= start && m->toMinutes() <= end) {
                sum += getter(*m);
                count++;
            }
        }
        if (count > 0) {
            std::cout << label << " -> Suma: " << sum << " W, Srednia: " << sum / count << " W" << std::endl;
        }
        else {
            std::cout << label << " -> Brak danych w zakresie." << std::endl;
        }
    }
};