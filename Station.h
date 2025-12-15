#ifndef STATION_H
#define STATION_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

class CompressorStation {
private:
    int id;
    std::string name;
    int totalWorkshops;
    int workingWorkshops;
    int stationClass;
    static int nextId;
    std::vector<int> incomingPipes_;
    std::vector<int> outgoingPipes_;

public:
    static CompressorStation createFromConsole();

    int getId() const { return id; }
    std::string getName() const { return name; }
    int getTotalWorkshops() const { return totalWorkshops; }
    int getWorkingWorkshops() const { return workingWorkshops; }
    int getStationClass() const { return stationClass; }
    double getUnusedPercentage() const;

    void startWorkshop();
    void stopWorkshop();
    void display() const;
    void saveToFile(std::ofstream& file) const;
    void loadFromFile(std::ifstream& file);

    void addIncomingPipe(int pipeId) { incomingPipes_.push_back(pipeId); }
    void addOutgoingPipe(int pipeId) { outgoingPipes_.push_back(pipeId); }

    const std::vector<int>& getIncomingPipes() const { return incomingPipes_; }
    const std::vector<int>& getOutgoingPipes() const { return outgoingPipes_; }
};

#endif