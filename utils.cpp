#include "utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <limits>

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void displayMainMenu() {
    std::cout << "\n=== Система управления трубопроводом ===\n";
    std::cout << "1. Добавить трубу\n";
    std::cout << "2. Добавить КС\n";
    std::cout << "3. Просмотр всех объектов\n";
    std::cout << "4. Редактировать объект\n";
    std::cout << "5. Удалить объект\n";
    std::cout << "6. Поиск и фильтрация\n";
    std::cout << "7. Пакетное редактирование\n";
    std::cout << "8. Соединить КС трубой\n";
    std::cout << "9. Топологическая сортировка\n";
    std::cout << "10. Сохранить данные\n";
    std::cout << "11. Загрузить данные\n";
    std::cout << "0. Выход\n";
    std::cout << "Выберите действие: ";
}

void displaySearchMenu() {
    std::cout << "\n=== Поиск и фильтрация ===\n";
    std::cout << "1. Найти трубы по названию\n";
    std::cout << "2. Найти трубы в ремонте / целые\n";
    std::cout << "3. Найти КС по названию\n";
    std::cout << "4. Найти КС по проценту простоя\n";
    std::cout << "0. Возврат в главное меню\n";
    std::cout << "Выберите действие: ";
}

int readIdFromConsole() {
    int id;
    std::cout << "Введите ID объекта: ";
    while (!(std::cin >> id) || id <= 0 || std::cin.peek() != '\n') {
        std::cout << "Ошибка: введите корректный положительный ID: ";
        clearInputBuffer();
    }
    return id;
}

int readIntFromConsole() {
    int value;
    while (!(std::cin >> value) || std::cin.peek() != '\n') {
        std::cout << "Ошибка: введите целое число: ";
        clearInputBuffer();
    }
    return value;
}

int readDiameterFromConsole() {
    const std::vector<int> allowed = { 500, 700, 1000, 1400 };
    std::cout << "Выберите диаметр трубы (500, 700, 1000, 1400): ";
    int d;
    while (true) {
        if (std::cin >> d) {
            if (std::find(allowed.begin(), allowed.end(), d) != allowed.end()) {
                clearInputBuffer();
                return d;
            }
        }
        std::cout << "Недопустимый диаметр. Повторите: ";
        clearInputBuffer();
    }
}

std::string readStringFromConsole(const std::string& prompt) {
    std::string input;
    std::cout << prompt;
    std::getline(std::cin >> std::ws, input);
    while (input.empty()) {
        std::cout << "Ошибка: введите непустую строку: ";
        std::getline(std::cin, input);
    }
    return input;
}

double readDoubleFromConsole(const std::string& prompt, double minVal, double maxVal) {
    double value;
    std::cout << prompt;
    while (!(std::cin >> value) || value < minVal || value > maxVal || std::cin.peek() != '\n') {
        std::cout << "Ошибка: введите число от " << minVal << " до " << maxVal << ": ";
        clearInputBuffer();
    }
    return value;
}

redirect_output_wrapper::redirect_output_wrapper(std::ostream& src)
    : old_buf(src.rdbuf()), stream(src) {
}

redirect_output_wrapper::~redirect_output_wrapper() {
    stream.rdbuf(old_buf);
}

void redirect_output_wrapper::redirect(std::ostream& dest) {
    stream.rdbuf(dest.rdbuf());
}

void logAction(const std::string& message) {
    static int counter = 1;
    std::ofstream log("log.txt", std::ios::app);
    if (log.is_open()) {
        log << "[" << counter++ << "] " << message << "\n";
        log.close();
    }
}