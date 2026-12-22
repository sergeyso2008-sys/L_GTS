#include "pipe.hpp"
#include "utils.hpp"

#include <algorithm>
#include <climits>
#include <cmath>
#include <fstream>
#include <iostream>

int Pipe::nextId = 1;

Pipe::Pipe(const std::string& name, int length, int diameter, bool inRepair)
    : id(nextId++), name(name), length(length), diameter(diameter), inRepair(inRepair) {}

long long Pipe::getCapacity() const {
    if (inRepair)
        return 0;

    return static_cast<long long>(0.4 * std::sqrt(std::pow(diameter, 5) / length));
}

std::istream& operator>>(std::istream& in, Pipe& pipe) {
    std::string name = readLine("Километровая отметка (название): ");
    int length = readInt("Длина в км (> 0): ", 1);
    int diameter = readInt("Диаметр в мм (> 0): ", 1);
    bool inRepair = readInt("В ремонте? 1 — да, 0 — нет: ", 0, 1) == 1;

    pipe = Pipe(name, length, diameter, inRepair);

    return in;
}

std::ostream& operator<<(std::ostream& out, const Pipe& pipe) {
    out << "ID " << pipe.id << " | Труба: " << pipe.name << ", " << pipe.length << " км, "
        << pipe.diameter << " мм, " << (pipe.inRepair ? "в ремонте" : "в работе");

    if (pipe.isFree())
        out << ", не подключена\n";
    else
        out << ", КС " << pipe.stationOut << " -> КС " << pipe.stationIn << '\n';

    return out;
}

std::ofstream& operator<<(std::ofstream& file, const Pipe& pipe) {
    file << pipe.id << '\n'
         << pipe.name << '\n'
         << pipe.length << '\n'
         << pipe.diameter << '\n'
         << pipe.inRepair << '\n'
         << pipe.stationOut << '\n'
         << pipe.stationIn << '\n';
    return file;
}

std::ifstream& operator>>(std::ifstream& file, Pipe& pipe) {
    file >> pipe.id;
    std::getline(file >> std::ws, pipe.name);
    file >> pipe.length >> pipe.diameter >> pipe.inRepair >> pipe.stationOut >> pipe.stationIn;

    if (!file || pipe.id < 1 || pipe.id == INT_MAX || pipe.length < 1 || pipe.diameter < 1) {
        file.setstate(std::ios::failbit);
        return file;
    }

    Pipe::nextId = std::max(Pipe::nextId, pipe.id + 1);
    return file;
}
