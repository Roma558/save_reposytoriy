#include "function.h"
#include "utils.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <string>
#include <queue>
#include <vector>
#include <unordered_map>

void Manager::addPipe() {
    Pipe newPipe = Pipe::createFromConsole();
    int id = newPipe.getId();
    pipes_[id] = newPipe;
    std::cout << "Труба добавлена с ID = " << id << std::endl;
    logAction("Добавлена труба с ID =" + std::to_string(id) + ", название: " + newPipe.getKilometerMark());
}

void Manager::addStation() {
    CompressorStation newStation = CompressorStation::createFromConsole();
    int id = newStation.getId();
    stations_[id] = newStation;
    std::cout << "КС добавлена с ID = " << id << std::endl;
    logAction("Добавлена КС ID=" + std::to_string(id) + ", название: " + newStation.getName());
}

void Manager::viewAllPipes() const {
    if (pipes_.empty()) {
        std::cout << "\nНет сохранённых труб.\n";
        return;
    }
    std::cout << "\n=== Все трубы ===\n";
    for (const auto& pair : pipes_) {
        pair.second.display();
    }
    logAction("Просмотр всех труб, всего: " + std::to_string(pipes_.size()));
}

void Manager::viewAllStations() const {
    if (stations_.empty()) {
        std::cout << "\nНет сохранённых КС.\n";
        return;
    }
    std::cout << "\n=== Все компрессорные станции ===\n";
    for (const auto& pair : stations_) {
        pair.second.display();
    }
    logAction("Просмотр всех КС, всего: " + std::to_string(stations_.size()));
}

void Manager::viewAllObjects() const {
    viewAllPipes();
    viewAllStations();
}

Pipe* Manager::getPipePtr(int id) {
    auto it = pipes_.find(id);
    return (it != pipes_.end()) ? &(it->second) : nullptr;
}

CompressorStation* Manager::getStationPtr(int id) {
    auto it = stations_.find(id);
    return (it != stations_.end()) ? &(it->second) : nullptr;
}

void Manager::editPipe() {
    if (pipes_.empty()) {
        std::cout << "\nНет труб для редактирования.\n";
        return;
    }
    viewAllPipes();
    int id = readIdFromConsole();
    Pipe* pipe = getPipePtr(id);
    if (pipe) {
        bool oldState = pipe->isUnderRepair();
        pipe->toggleRepair();
        logAction("Отредактирована труба ID=" + std::to_string(id) +
            ", состояние изменено с " + (oldState ? "целая" : "в ремонте") +
            " на " + (pipe->isUnderRepair() ? "целая" : "в ремонте"));
    }
    else {
        std::cout << "Труба с ID " << id << " не найдена.\n";
        logAction("Попытка редактирования несуществующей трубы ID=" + std::to_string(id));
    }
}

void Manager::editStation() {
    if (stations_.empty()) {
        std::cout << "\nНет КС для редактирования.\n";
        return;
    }
    viewAllStations();
    int id = readIdFromConsole();
    CompressorStation* station = getStationPtr(id);
    if (station) {
        std::cout << "Выберите действие:\n1. Запустить цех\n2. Остановить цех\n";
        int choice;
        while (!(std::cin >> choice) || (choice != 1 && choice != 2) || std::cin.peek() != '\n') {
            std::cout << "Ошибка: введите 1 или 2: ";
            clearInputBuffer();
        }
        if (choice == 1) {
            station->startWorkshop();
        }
        else {
            station->stopWorkshop();
        }
        logAction("Отредактирована КС ID=" + std::to_string(id) +
            ", действие: " + (choice == 1 ? "запуск цеха" : "остановка цеха"));
    }
    else {
        std::cout << "КС с ID " << id << " не найдена.\n";
        logAction("Попытка редактирования несуществующей КС ID=" + std::to_string(id));
    }
}

void Manager::deletePipe() {
    if (pipes_.empty()) {
        std::cout << "\nНет труб для удаления.\n";
        return;
    }
    viewAllPipes();
    int id = readIdFromConsole();
    if (pipes_.erase(id)) {
        std::cout << "Труба с ID " << id << " удалена.\n";
        logAction("Удалена труба ID=" + std::to_string(id));
    }
    else {
        std::cout << "Труба с ID " << id << " не найдена.\n";
        logAction("Попытка удаления несуществующей трубы ID=" + std::to_string(id));
    }
}

void Manager::deleteStation() {
    if (stations_.empty()) {
        std::cout << "\nНет КС для удаления.\n";
        return;
    }
    viewAllStations();
    int id = readIdFromConsole();
    if (stations_.erase(id)) {
        std::cout << "КС с ID " << id << " удалена.\n";
        logAction("Удалена КС ID=" + std::to_string(id));
    }
    else {
        std::cout << "КС с ID " << id << " не найдена.\n";
        logAction("Попытка удаления несуществующей КС ID=" + std::to_string(id));
    }
}

void Manager::deleteObject() {
    std::cout << "Удалить: 1 - трубу, 2 - КС: ";
    int type;
    while (!(std::cin >> type) || (type != 1 && type != 2) || std::cin.peek() != '\n') {
        std::cout << "Ошибка: введите 1 или 2: ";
        clearInputBuffer();
    }
    if (type == 1) {
        deletePipe();
    }
    else {
        deleteStation();
    }
}

void Manager::searchPipesByName() const {
    if (pipes_.empty()) {
        std::cout << "\nНет труб для поиска.\n";
        return;
    }
    std::string name = readStringFromConsole("Введите название(или часть названия) трубы для поиска: ");

    int count = 0;
    std::cout << "\nРезультаты поиска:\n";
    for (const auto& pair : pipes_) {
        const std::string& fullName = pair.second.getKilometerMark();
        if (fullName.find(name) != std::string::npos) { 
            pair.second.display();
            count++;
        }
    }
    if (count == 0) {
        std::cout << "Труб, содержащих '" << name << "', не найдено.\n";
    }
    logAction("Выполнен поиск труб по подстроке: '" + name + "', найдено: " + std::to_string(count));
}

void Manager::searchPipesByRepairStatus() const {
    if (pipes_.empty()) {
        std::cout << "\nНет труб для поиска.\n";
        return;
    }
    std::cout << "Искать трубы: 0 — в ремонте, 1 — целые: ";
    int state;
    while (!(std::cin >> state) || (state != 0 && state != 1) || std::cin.peek() != '\n') {
        std::cout << "Ошибка: введите 0 или 1: ";
        clearInputBuffer();
    }
    bool target = (state == 1);
    int count = 0;
    std::cout << "\nРезультаты поиска:\n";
    for (const auto& pair : pipes_) {
        if (pair.second.isUnderRepair() == target) {
            pair.second.display();
            count++;
        }
    }
    if (count == 0) {
        std::cout << "Труб с таким состоянием не найдено.\n";
    }
    logAction("Выполнен поиск труб по состоянию (целая=" + std::to_string(target) + "), найдено: " + std::to_string(count));
}

void Manager::searchStationsByName() const {
    if (stations_.empty()) {
        std::cout << "\nНет КС для поиска.\n";
        return;
    }
    std::string name = readStringFromConsole("Введите название(или часть названия) КС для поиска: ");
    int count = 0;
    std::cout << "\nРезультаты поиска:\n";
    for (const auto& pair : stations_) {
        const std::string& fullName = pair.second.getName();
        if (fullName.find(name) != std::string::npos) { 
            pair.second.display();
            count++;
        }
    }
    if (count == 0) {
        std::cout << "КС, содержащих '" << name << "', не найдено.\n";
    }
    logAction("Выполнен поиск КС по подстроке: '" + name + "', найдено: " + std::to_string(count));
}

void Manager::searchStationsByUnusedPercentage() const {
    if (stations_.empty()) {
        std::cout << "\nНет КС для поиска.\n";
        return;
    }
    double minP = readDoubleFromConsole("Мин. процент простоя (0–100): ", 0.0, 100.0);
    double maxP = readDoubleFromConsole("Макс. процент простоя: ", minP, 100.0);
    int count = 0;
    std::cout << "\nРезультаты поиска (простой от " << minP << "% до " << maxP << "%):\n";
    for (const auto& pair : stations_) {
        double p = pair.second.getUnusedPercentage();
        if (p >= minP && p <= maxP) {
            pair.second.display();
            count++;
        }
    }
    if (count == 0) {
        std::cout << "КС с таким процентом простоя не найдено.\n";
    }
    logAction("Выполнен поиск КС по проценту простоя (" +
        std::to_string(minP) + "-" + std::to_string(maxP) + "%), найдено: " + std::to_string(count));
}

void Manager::handleSearchMenu() {
    int choice;
    do {
        displaySearchMenu();
        choice = readIntFromConsole(); // или readIdFromConsole()

        switch (choice) {
        case 1: searchPipesByName(); break;
        case 2: searchPipesByRepairStatus(); break;
        case 3: searchStationsByName(); break;
        case 4: searchStationsByUnusedPercentage(); break;
        case 0: std::cout << "Возврат в главное меню.\n"; break;
        default: std::cout << "Неизвестная команда.\n";
        }

    } while (choice != 0);
}

void Manager::batchEditPipes() {
    if (pipes_.empty()) {
        std::cout << "\nНет труб для пакетного редактирования.\n";
        return;
    }

    std::cout << "\n=== ПАКЕТНОЕ РЕДАКТИРОВАНИЕ ТРУБ ===" << std::endl;
    std::cout << "1. По названию\n2. По статусу ремонта\n3. Все трубы\nВыберите фильтр: ";

    int filterChoice;
    if (!(std::cin >> filterChoice)) {
        std::cout << "Неверный ввод." << std::endl;
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    PipeMap found;
    std::string filterDesc;

    switch (filterChoice) {
    case 1: {
        std::string name = readStringFromConsole("Введите название трубы: ");
        for (const auto& pair : pipes_) {
            if (pair.second.getKilometerMark() == name) {
                found.emplace(pair.first, pair.second);
            }
        }
        filterDesc = "по названию '" + name + "'";
        break;
    }
    case 2: {
        std::cout << "Искать трубы в ремонте? (0 - Да, 1 - Нет): ";
        int status;
        if (!(std::cin >> status)) {
            std::cout << "Неверный ввод." << std::endl;
            clearInputBuffer();
            return;
        }
        clearInputBuffer();
        bool repairStatus = (status == 0);
        for (const auto& pair : pipes_) {
            if (pair.second.isUnderRepair() == !repairStatus) {
                found.emplace(pair.first, pair.second);
            }
        }
        filterDesc = "по статусу (в ремонте=" + std::to_string(status == 0) + ")";
        break;
    }
    case 3:
        found = pipes_;
        filterDesc = "все трубы";
        break;
    default:
        std::cout << "Неверный выбор." << std::endl;
        return;
    }

    if (found.empty()) {
        std::cout << "Трубы не найдены." << std::endl;
        logAction("Пакетное редактирование: фильтр " + filterDesc + " — не найдено труб");
        return;
    }

    std::cout << "\nНайдено труб: " << found.size() << std::endl;
    for (const auto& pair : found) {
        pair.second.display();
    }

    std::cout << "\n1. Изменить статус у всех\n2. Выбрать ID\nВыберите: ";
    int actionChoice;
    if (!(std::cin >> actionChoice)) {
        std::cout << "Неверный ввод." << std::endl;
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (actionChoice == 1) {
        std::cout << "Установить 'целая'? (0 - Да, 1 - В ремонте): ";
        int status;
        if (std::cin >> status) {
            clearInputBuffer();
            bool repairStatus = (status == 1);
            int changed = 0;
            for (const auto& pair : found) {
                pipes_[pair.first].setUnderRepair(repairStatus);
                changed++;
            }
            std::cout << "Статус изменён у " << changed << " труб." << std::endl;
            logAction("Пакетное редактирование: " + filterDesc + ", изменено " + std::to_string(changed) + " труб");
        }
        else {
            std::cout << "Неверный ввод." << std::endl;
            clearInputBuffer();
        }
    }
    else if (actionChoice == 2) {
        std::cout << "Введите ID через пробел: ";
        std::string line;
        std::getline(std::cin >> std::ws, line);
        if (line.empty()) {
            std::cout << "Не введены ID." << std::endl;
            return;
        }

        std::istringstream ss(line);
        std::vector<int> selectedIds;
        int id;
        while (ss >> id) {
            selectedIds.push_back(id);
        }

        std::cout << "Установить статус 'целая'? (1 - Да, 0 - В ремонте): ";
        int status;
        if (std::cin >> status) {
            clearInputBuffer();
            bool repairStatus = (status == 1);
            int changed = 0;
            for (int selectedId : selectedIds) {
                if (pipes_.count(selectedId)) {
                    pipes_[selectedId].setUnderRepair(repairStatus);
                    changed++;
                }
            }
            std::cout << "Статус изменён у " << changed << " труб." << std::endl;
            logAction("Пакетное редактирование: " + filterDesc + ", выбрано " +
                std::to_string(selectedIds.size()) + " ID, изменено " + std::to_string(changed));
        }
        else {
            std::cout << "Неверный ввод." << std::endl;
            clearInputBuffer();
        }
    }
}

void Manager::batchEditStations() {
    if (stations_.empty()) {
        std::cout << "\nНет КС для пакетного редактирования.\n";
        return;
    }

    std::cout << "\n=== ПАКЕТНОЕ РЕДАКТИРОВАНИЕ КС ===" << std::endl;
    std::cout << "1. По названию\n2. По проценту простоя\n3. Все КС\nВыберите фильтр: ";

    int filterChoice;
    if (!(std::cin >> filterChoice)) {
        std::cout << "Неверный ввод." << std::endl;
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    StationMap found;
    std::string filterDesc;

    switch (filterChoice) {
    case 1: {
        std::string name = readStringFromConsole("Введите название КС: ");
        for (const auto& pair : stations_) {
            if (pair.second.getName() == name) {
                found.emplace(pair.first, pair.second);
            }
        }
        filterDesc = "по названию '" + name + "'";
        break;
    }
    case 2: {
        double minP = readDoubleFromConsole("Мин. процент: ", 0.0, 100.0);
        double maxP = readDoubleFromConsole("Макс. процент: ", minP, 100.0);
        for (const auto& pair : stations_) {
            double p = pair.second.getUnusedPercentage();
            if (p >= minP && p <= maxP) {
                found.emplace(pair.first, pair.second);
            }
        }
        filterDesc = "по проценту (" + std::to_string(minP) + "-" + std::to_string(maxP) + "%)";
        break;
    }
    case 3:
        found = stations_;
        filterDesc = "все КС";
        break;
    default:
        std::cout << "Неверный выбор." << std::endl;
        return;
    }

    if (found.empty()) {
        std::cout << "КС не найдены." << std::endl;
        logAction("Пакетное редактирование КС: " + filterDesc + " — не найдено");
        return;
    }

    std::cout << "\nНайдено КС: " << found.size() << std::endl;
    for (const auto& pair : found) {
        pair.second.display();
    }

    std::cout << "\n1. Запустить цехи\n2. Остановить цехи\n3. Выбрать ID\nВыберите: ";
    int actionChoice;
    if (!(std::cin >> actionChoice)) {
        std::cout << "Неверный ввод." << std::endl;
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (actionChoice == 1 || actionChoice == 2) {
        int changed = 0;
        for (const auto& pair : found) {
            auto& station = stations_[pair.first];
            if (actionChoice == 1 && station.getWorkingWorkshops() < station.getTotalWorkshops()) {
                station.startWorkshop();
                changed++;
            }
            else if (actionChoice == 2 && station.getWorkingWorkshops() > 0) {
                station.stopWorkshop();
                changed++;
            }
        }
        std::cout << "Действие выполнено для " << changed << " КС." << std::endl;
        logAction("Пакетное редактирование КС: " + filterDesc + ", действие=" + std::to_string(actionChoice) + ", изменено=" + std::to_string(changed));
    }
    else if (actionChoice == 3) {
        std::cout << "Введите ID КС через пробел: ";
        std::string line;
        std::getline(std::cin >> std::ws, line);
        if (line.empty()) {
            std::cout << "Не введены ID." << std::endl;
            return;
        }

        std::istringstream ss(line);
        std::vector<int> selectedIds;
        int id;
        while (ss >> id) {
            selectedIds.push_back(id);
        }

        std::cout << "1. Запустить цехи\n2. Остановить цехи\nВыберите: ";
        int act;
        if (!(std::cin >> act) || (act != 1 && act != 2)) {
            std::cout << "Неверный ввод." << std::endl;
            clearInputBuffer();
            return;
        }
        clearInputBuffer();

        int changed = 0;
        for (int stationId : selectedIds) {
            if (stations_.count(stationId)) {
                auto& station = stations_[stationId];
                if (act == 1 && station.getWorkingWorkshops() < station.getTotalWorkshops()) {
                    station.startWorkshop();
                    changed++;
                }
                else if (act == 2 && station.getWorkingWorkshops() > 0) {
                    station.stopWorkshop();
                    changed++;
                }
            }
        }
        std::cout << "Действие выполнено для " << changed << " КС." << std::endl;
        logAction("Пакетное редактирование КС: " + filterDesc + ", выбрано " +
            std::to_string(selectedIds.size()) + " ID, действие=" + std::to_string(act) + ", изменено=" + std::to_string(changed));
    }
}

void Manager::connectStations() {
    if (stations_.empty()) {
        std::cout << "Нет КС для соединения.\n";
        return;
    }

    std::cout << "Введите ID КС-источника: ";
    int fromId = readIdFromConsole();
    std::cout << "Введите ID КС-приёмника: ";
    int toId = readIdFromConsole();

    if (stations_.find(fromId) == stations_.end()) {
        std::cout << "КС с ID " << fromId << " не существует.\n";
        return;
    }
    if (stations_.find(toId) == stations_.end()) {
        std::cout << "КС с ID " << toId << " не существует.\n";
        return;
    }

    int diameter = readDiameterFromConsole();

    int foundPipeId = -1;
    for (const auto& pair : pipes_) {
        const Pipe& p = pair.second;
        if (!p.isConnected() && p.getDiameter() == diameter) {
            foundPipeId = pair.first;
            break;
        }
    }

    Pipe* pipeToConnect = nullptr;

    if (foundPipeId != -1) {
        pipeToConnect = &pipes_.at(foundPipeId);
        std::cout << "Используем существующую трубу ID=" << foundPipeId << "\n";
    }
    else {
        std::cout << "Свободных труб диаметра " << diameter << " мм нет. Создаём новую...\n";

        int newId = 1;
        while (pipes_.count(newId)) {
            newId++;
        }

        Pipe newPipe(newId, "Автосозданная труба", diameter);
        pipes_[newId] = newPipe; 

        pipeToConnect = &pipes_.at(newId);
        std::cout << "Создана новая труба ID=" << newId << "\n";
    }

    pipeToConnect->setFromStationId(fromId);
    pipeToConnect->setToStationId(toId);

    stations_.at(fromId).addOutgoingPipe(pipeToConnect->getId());
    stations_.at(toId).addIncomingPipe(pipeToConnect->getId());

    std::cout << "КС " << fromId << " соединена с КС " << toId
        << " трубой ID=" << pipeToConnect->getId() << "\n";
    logAction("Соединены КС " + std::to_string(fromId) + " -> " + std::to_string(toId) +
        " трубой ID=" + std::to_string(pipeToConnect->getId()));
}

void Manager::topologicalSort() {
    if (stations_.empty()) {
        std::cout << "Нет КС для сортировки.\n";
        return;
    }

    std::unordered_map<int, int> inDegree;
    for (const auto& pair : stations_) {
        inDegree[pair.first] = 0;
    }

    for (const auto& pipePair : pipes_) {
        const Pipe& p = pipePair.second;
        if (p.isConnected()) {
            inDegree[p.getToStationId()]++;
        }
    }

    std::queue<int> q;
    for (const auto& pair : inDegree) {
        if (pair.second == 0) {
            q.push(pair.first);
        }
    }

    std::vector<int> result;
    while (!q.empty()) {
        int stationId = q.front();
        q.pop();
        result.push_back(stationId);

        const auto& outgoing = stations_.at(stationId).getOutgoingPipes();
        for (int pipeId : outgoing) {
            const Pipe& p = pipes_.at(pipeId);
            if (p.isConnected()) {
                inDegree[p.getToStationId()]--;
                if (inDegree[p.getToStationId()] == 0) {
                    q.push(p.getToStationId());
                }
            }
        }
    }

    if (result.size() != stations_.size()) {
        std::cout << "Ошибка: в сети обнаружен цикл! Топологическая сортировка невозможна.\n";
        return;
    }

    std::cout << "\nТопологический порядок КС:\n";
    for (int id : result) {
        std::cout << id << " ";
    }
    std::cout << "\n";
}

void Manager::saveToFile() const {
    std::string filename;
    std::cout << "Введите имя файла для сохранения: ";
    std::getline(std::cin >> std::ws, filename);

    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Ошибка: не удалось создать файл '" << filename << "'\n";
        logAction("Ошибка сохранения: не удалось создать файл '" + filename + "'");
        return;
    }

    file << "PIPES_COUNT " << pipes_.size() << "\n";
    for (const auto& pair : pipes_) {
        pair.second.saveToFile(file);
    }

    file << "STATIONS_COUNT " << stations_.size() << "\n";
    for (const auto& pair : stations_) {
        pair.second.saveToFile(file);
    }

    file.close();
    std::cout << "Данные сохранены в файл '" << filename << "'\n";
    logAction("Данные сохранены в файл '" + filename + "', труб: " + std::to_string(pipes_.size()) +
        ", КС: " + std::to_string(stations_.size()));
}

void Manager::loadFromFile() {
    std::string filename;
    std::cout << "Введите имя файла для загрузки: ";
    std::getline(std::cin >> std::ws, filename);

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Ошибка: не удалось открыть файл '" << filename << "'\n";
        logAction("Ошибка загрузки: не удалось открыть файл '" + filename + "'");
        return;
    }

    pipes_.clear();
    stations_.clear();

    std::string line;
    size_t pipesCount = 0, stationsCount = 0;

    if (file >> line && line == "PIPES_COUNT") {
        file >> pipesCount;
        file.ignore();
    }

    for (size_t i = 0; i < pipesCount; ++i) {
        std::string marker;
        if (std::getline(file, marker) && marker == "PIPE") {
            Pipe p;
            p.loadFromFile(file);
            pipes_[p.getId()] = p;
        }
    }

    if (file >> line && line == "STATIONS_COUNT") {
        file >> stationsCount;
        file.ignore();
    }

    for (size_t i = 0; i < stationsCount; ++i) {
        std::string marker;
        if (std::getline(file, marker) && marker == "STATION") {
            CompressorStation cs;
            cs.loadFromFile(file);
            stations_[cs.getId()] = cs;
        }
    }

    file.close();
    std::cout << "Загружено: " << pipes_.size() << " труб, " << stations_.size() << " КС из файла '" << filename << "'\n";
    logAction("Данные загружены из файла '" + filename + "', труб: " + std::to_string(pipes_.size()) +
        ", КС: " + std::to_string(stations_.size()));
}