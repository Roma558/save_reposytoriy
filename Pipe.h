#ifndef PIPE_H
#define PIPE_H

#include <string>
#include <fstream>

class Pipe {
private:
    int id_ = -1;
    std::string kilometerMark_;
    bool underRepair_ = false;
    int diameter_ = 0;
    int fromStationId_ = -1;
    int toStationId_ = -1;

public:
    Pipe() = default;

    Pipe(int id, const std::string& name, int diameter)
        : id_(id), kilometerMark_(name), diameter_(diameter),
        underRepair_(false), fromStationId_(-1), toStationId_(-1) {
    }

    static Pipe createFromConsole();

    int getId() const { return id_; }
    const std::string& getKilometerMark() const { return kilometerMark_; }
    bool isUnderRepair() const { return underRepair_; }
    int getDiameter() const { return diameter_; }
    int getFromStationId() const { return fromStationId_; }
    int getToStationId() const { return toStationId_; }
    bool isConnected() const { return fromStationId_ != -1 && toStationId_ != -1; }

    void setFromStationId(int id) { fromStationId_ = id; }
    void setToStationId(int id) { toStationId_ = id; }
    void toggleRepair() { underRepair_ = !underRepair_; }
    void setUnderRepair(bool state) { underRepair_ = state; }

    void display() const;
    void saveToFile(std::ofstream& file) const;
    void loadFromFile(std::ifstream& file);
};

#endif 