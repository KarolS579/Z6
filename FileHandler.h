#pragma once
#include "EnergyTree.h"
#include <string>
#include <memory>

class FileHandler {
public:
    void loadCSV(const std::string& filename, EnergyTree& tree);
    void saveToBinary(const std::string& filename, EnergyTree& tree);
    void loadFromBinary(const std::string& filename, EnergyTree& tree);

private:
    std::string generateTimestampFilename(const std::string& prefix, const std::string& ext);
    std::shared_ptr<Measurement> parseLine(const std::string& line);
};