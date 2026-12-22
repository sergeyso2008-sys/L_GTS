#pragma once
#include <string>

class Pipe {
    static int nextId;
    int id;
    std::string name;
    int length;
    int diameter;
    bool inRepair;

public:
    Pipe() = default;
    Pipe(const std::string& name, int length, int diameter, bool inRepair);

    static void resetNextId() { nextId = 1; }

    int getId() const { return id; }
    const std::string& getName() const { return name; }
    bool getRepair() const { return inRepair; }

    void edit(bool repair) { inRepair = repair; }

    friend std::istream& operator>>(std::istream& in, Pipe& pipe);
    friend std::ostream& operator<<(std::ostream& out, const Pipe& pipe);
    friend std::ifstream& operator>>(std::ifstream& file, Pipe& pipe);
    friend std::ofstream& operator<<(std::ofstream& file, const Pipe& pipe);
};
