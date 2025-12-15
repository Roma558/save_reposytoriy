#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include "function.h"

void clearInputBuffer();
void displayMainMenu();
void displaySearchMenu();
void logAction(const std::string& message);

int readIdFromConsole();
int readIntFromConsole();
int readDiameterFromConsole();
std::string readStringFromConsole(const std::string& prompt);
double readDoubleFromConsole(const std::string& prompt, double minVal = 0.0, double maxVal = 100.0);

class redirect_output_wrapper {
    std::ostream& stream;
    std::streambuf* const old_buf;

public:
    explicit redirect_output_wrapper(std::ostream& src);
    ~redirect_output_wrapper();
    void redirect(std::ostream& dest);
};

#endif 