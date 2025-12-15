#ifndef FUNCTION_H
#define FUNCTION_H

#include "Pipe.h"
#include "Station.h"
#include <unordered_map>
#include <functional>

using PipeMap = std::unordered_map<int, Pipe>;
using StationMap = std::unordered_map<int, CompressorStation>;

class Manager {
private:
    PipeMap pipes_;
    StationMap stations_;

public:

    void addPipe();
    void addStation();

    void viewAllObjects() const;
    void viewAllPipes() const;        
    void viewAllStations() const;

    Pipe* getPipePtr(int id);
    CompressorStation* getStationPtr(int id);

    void editPipe();
    void editStation();
    void batchEditPipes();
    void batchEditStations();

    void deletePipe();
    void deleteStation();
    void deleteObject();

    void searchPipesByName() const;
    void searchPipesByRepairStatus() const;
    void searchStationsByName() const;
    void searchStationsByUnusedPercentage() const;
    void handleSearchMenu(); 

    void saveToFile() const;
    void loadFromFile();

    void connectStations(); 
    void topologicalSort(); 
};

#endif 