#include "Pipe.h"
#include "utils.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>

Pipe Pipe::createFromConsole() {
    static int nextId = 1;
    std::string name = readStringFromConsole("Введите название трубы: ");
    int diameter = readDiameterFromConsole();
    return Pipe(nextId++, name, diameter);
}

void Pipe::display() const {
    std::cout << "Труба ID=" << id_
        << ", Название: " << kilometerMark_
        << ", Диаметр: " << diameter_ << " мм"
        << ", Состояние: " << (underRepair_ ? "в ремонте" : "целая")
        << ", Подключена: " << (isConnected() ? "да" : "нет");
    if (isConnected()) {
        std::cout << " (" << fromStationId_ << " -> " << toStationId_ << ")";
    }
    std::cout << "\n";
}

void Pipe::saveToFile(std::ofstream& file) const {
    file << "PIPE\n";
    file << id_ << "\n";
    file << kilometerMark_ << "\n";
    file << underRepair_ << "\n";
    file << diameter_ << "\n";
    file << fromStationId_ << "\n";
    file << toStationId_ << "\n";
}

void Pipe::loadFromFile(std::ifstream& file) {
    std::getline(file, kilometerMark_);
    file >> underRepair_;
    file >> diameter_;
    file >> fromStationId_;
    file >> toStationId_;
    file.ignore(); 
}