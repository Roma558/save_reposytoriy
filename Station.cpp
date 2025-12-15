#include "Station.h"
#include "utils.h"
#include <iostream>
#include <string>
#include <limits>

int CompressorStation::nextId = 1;

CompressorStation CompressorStation::createFromConsole() {
    std::string name;
    int total, working, cls;

    std::cout << "Название КС: ";
    std::getline(std::cin >> std::ws, name);
    while (name.empty()) {
        std::cout << "Ошибка: название не может быть пустым. Повторите ввод: ";
        std::getline(std::cin, name);
    }

    std::cout << "Количество цехов (1–100): ";
    while (!(std::cin >> total) || total <= 0 || total > 100 || std::cin.peek() != '\n') {
        std::cout << "Ошибка: введите число от 1 до 100: ";
        clearInputBuffer();
    }

    std::cout << "Количество работающих цехов (0–" << total << "): ";
    while (!(std::cin >> working) || working < 0 || working > total || std::cin.peek() != '\n') {
        std::cout << "Ошибка: введите корректное число: ";
        clearInputBuffer();
    }

    std::cout << "Класс станции (1–10): ";
    while (!(std::cin >> cls) || cls < 1 || cls > 10 || std::cin.peek() != '\n') {
        std::cout << "Ошибка: введите класс от 1 до 10: ";
        clearInputBuffer();
    }

    CompressorStation cs;
    cs.id = nextId++;
    cs.name = name;
    cs.totalWorkshops = total;
    cs.workingWorkshops = working;
    cs.stationClass = cls;
    return cs;
}

double CompressorStation::getUnusedPercentage() const {
    if (totalWorkshops == 0) return 0.0;
    return 100.0 * (totalWorkshops - workingWorkshops) / totalWorkshops;
}

void CompressorStation::display() const {
    std::cout << "ID КС: " << id << " Название: " << name
        << " | Цехов: " << totalWorkshops
        << " | Работает: " << workingWorkshops
        << " | Простой: " << getUnusedPercentage() << "%"
        << " | Класс: " << stationClass << std::endl;
}

void CompressorStation::startWorkshop() {
    if (workingWorkshops < totalWorkshops) {
        workingWorkshops++;
        std::cout << "Цех запущен. Работающих: " << workingWorkshops << std::endl;
    }
    else {
        std::cout << "Все цеха уже работают." << std::endl;
    }
}

void CompressorStation::stopWorkshop() {
    if (workingWorkshops > 0) {
        workingWorkshops--;
        std::cout << "Цех остановлен. Работающих: " << workingWorkshops << std::endl;
    }
    else {
        std::cout << "Все цеха уже остановлены." << std::endl;
    }
}

void CompressorStation::saveToFile(std::ofstream& file) const {
    file << "STATION\n";
    file << id << "\n";
    file << name << "\n";
    file << totalWorkshops << "\n";
    file << workingWorkshops << "\n";
    file << stationClass << "\n";
}

void CompressorStation::loadFromFile(std::ifstream& file) {
    file >> id;
    file.ignore();
    std::getline(file, name);
    file >> totalWorkshops >> workingWorkshops >> stationClass;
    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (id >= nextId) {
        nextId = id + 1;
    }
}