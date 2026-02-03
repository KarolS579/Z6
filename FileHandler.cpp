#include "FileHandler.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <chrono>
#include <iomanip>
#include <algorithm>

std::string FileHandler::generateTimestampFilename(const std::string& prefix, const std::string& ext) {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm ltm;
    localtime_s(&ltm, &t);

    std::stringstream ss;
    ss << prefix << std::put_time(&ltm, "%Y%m%d_%H%M%S") << ext;
    return ss.str();
}

std::shared_ptr<Measurement> FileHandler::parseLine(const std::string& line) {
    std::string cleanLine = line;
    cleanLine.erase(std::remove(cleanLine.begin(), cleanLine.end(), '\"'), cleanLine.end());
    std::replace(cleanLine.begin(), cleanLine.end(), ',', ' ');

    std::stringstream ss(cleanLine);
    auto m = std::make_shared<Measurement>();
    std::string dateStr, timeStr;

    if (!(ss >> dateStr >> timeStr)) throw std::runtime_error("Format error");
    if (!(ss >> m->autoCons >> m->exportW >> m->importW >> m->consumption >> m->production))
        throw std::runtime_error("Data error");

    sscanf_s(dateStr.c_str(), "%d.%d.%d", &m->day, &m->month, &m->year);
    sscanf_s(timeStr.c_str(), "%d:%d", &m->hour, &m->minute);

    return m;
}

void FileHandler::loadCSV(const std::string& filename, EnergyTree& tree) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Blad: Brak pliku " << filename << std::endl;
        return;
    }

    std::string logName = generateTimestampFilename("log_", ".txt");
    std::ofstream log(logName);
    std::string line;
    std::getline(file, line); // Pomiñ nag³ówek

    int ok = 0;
    while (std::getline(file, line)) {
        try {
            auto m = parseLine(line);
            tree.add(m);
            ok++;
        }
        catch (...) { continue; }
    }
    std::cout << "Wczytano: " << ok << " rekordow." << std::endl;
}

void FileHandler::saveToBinary(const std::string& filename, EnergyTree& tree) {
    std::ofstream file(filename, std::ios::binary);
    auto data = tree.getLinearData();
    size_t size = data.size();
    file.write((char*)&size, sizeof(size));
    for (const auto& m : data) {
        file.write((char*)m.get(), sizeof(Measurement));
    }
    std::cout << "Zapisano binarnie." << std::endl;
}

void FileHandler::loadFromBinary(const std::string& filename, EnergyTree& tree) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) return;
    size_t size;
    file.read((char*)&size, sizeof(size));
    for (size_t i = 0; i < size; ++i) {
        auto m = std::make_shared<Measurement>();
        file.read((char*)m.get(), sizeof(Measurement));
        tree.add(m);
    }
    std::cout << "Wczytano z pliku binarnego." << std::endl;
}