#include "function.h"
#include "utils.h"
#include <iostream>

int main() {
    Manager manager;
    int choice;

    std::cout << "Добро пожаловать в систему управления трубопроводами и КС!\n";

    while (true) {
        displayMainMenu();
        choice = readIntFromConsole();

        switch (choice) {
        case 1:
            manager.addPipe();
            break;
        case 2:
            manager.addStation();
            break;
        case 3:
            manager.viewAllObjects();
            break;
        case 4: {
            std::cout << "Редактировать: 1 - трубу, 2 - КС: ";
            int editChoice = readIntFromConsole();
            if (editChoice == 1) manager.editPipe();
            else if (editChoice == 2) manager.editStation();
            else std::cout << "Неверный выбор.\n";
            break;
        }
        case 5:
            manager.deleteObject(); 
            break;
        case 6:
            manager.handleSearchMenu(); 
            break;
        case 7: {
            std::cout << "Пакетное редактирование: 1 - трубы, 2 - КС: ";
            int batchChoice = readIntFromConsole();
            if (batchChoice == 1) manager.batchEditPipes();
            else if (batchChoice == 2) manager.batchEditStations();
            else std::cout << "Неверный выбор.\n";
            break;
        }
        case 8: 
            manager.connectStations(); 
            break;
        case 9: 
            manager.topologicalSort(); 
            break;
        case 10:
            manager.saveToFile();
            break;
        case 11:
            manager.loadFromFile();
            break;
        case 0:
            std::cout << "Выход из программы.\n";
            return 0;
        default:
            std::cout << "Неверный выбор. Попробуйте снова.\n";
        }
    }
}