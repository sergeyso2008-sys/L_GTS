#pragma once

#include <string>

class Station {
    static int nextId;
    int id{};
    std::string name;
    int workshops{};
    int active{};
    int stationClass{};

public:
    Station() = default;
    Station(const std::string& name, int workshops, int active, int stationClass);

    static void resetNextId() { nextId = 1; }

    int getId() const { return id; }
    const std::string& getName() const { return name; }

    void edit();
    double idlePercent() const;

    friend std::istream& operator>>(std::istream& in, Station& station);
    friend std::ostream& operator<<(std::ostream& out, const Station& station);
    friend std::ifstream& operator>>(std::ifstream& file, Station& station);
    friend std::ofstream& operator<<(std::ofstream& file, const Station& station);
};
