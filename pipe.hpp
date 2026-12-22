#pragma once
#include <string>

class Pipe {
    static int nextId;
    int id;
    std::string name;
    int length;
    int diameter;
    bool inRepair;
    int stationOut = -1;
    int stationIn = -1;

public:
    Pipe() = default;
    Pipe(const std::string& name, int length, int diameter, bool inRepair);

    static void resetNextId() { nextId = 1; }

    int getId() const { return id; }
    const std::string& getName() const { return name; }
    int getLength() const { return length; }
    int getDiameter() const { return diameter; }
    bool getRepair() const { return inRepair; }
    int getStationOut() const { return stationOut; }
    int getStationIn() const { return stationIn; }

    void edit(bool repair) { inRepair = repair; }

    long long getCapacity() const;
    bool isAvailable() const { return !inRepair && !isFree(); }

    bool isFree() const { return stationOut == -1 && stationIn == -1; }
    void connect(int outId, int inId) { stationOut = outId; stationIn = inId; }
    void disconnect() { stationOut = -1; stationIn = -1; }

    friend std::istream& operator>>(std::istream& in, Pipe& pipe);
    friend std::ostream& operator<<(std::ostream& out, const Pipe& pipe);
    friend std::ifstream& operator>>(std::ifstream& file, Pipe& pipe);
    friend std::ofstream& operator<<(std::ofstream& file, const Pipe& pipe);
};
