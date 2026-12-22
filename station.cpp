#include "station.hpp"
#include "utils.hpp"

#include <algorithm>
#include <climits>
#include <fstream>
#include <iostream>

int Station::nextId = 1;

Station::Station(const std::string& name, int workshops, int active, int stationClass)
: id(nextId++), name(name), workshops(workshops), active(active), stationClass(stationClass) {}

double Station::idlePercent() const {
    return 100.0 * (workshops - active) / workshops;
}

std::istream& operator>>(std::istream& in, Station& station) {
    std::string name = readLine("Название КС: ");
    int workshops = readInt("Количество цехов (1–1000): ", 1, 1000);
    int active = readInt("Цехов в работе: ", 0, workshops);
    int stationClass = readInt("Класс КС (1–3): ", 1, 3);

    station = Station(name, workshops, active, stationClass);

    return in;
}


std::ostream& operator<<(std::ostream& out, const Station& station) {
    out << "ID " << station.id << " | КС: " << station.name << ", класс " << station.stationClass
        << ", цехов в работе: " << station.active << " из " << station.workshops
        << ", простаивает " << station.idlePercent() << "%\n";
    return out;
}

void Station::edit() {
    int action = readInt("1 — запустить цех, 2 — остановить цех: ", 1, 2);

    if (action == 1) {
        if (active < workshops) {
            ++active;
            std::cout << "Цех запущен.\n";
        } else {
            std::cout << "Все цеха уже запущены.\n";
        }
    }

    if (action == 2) {
        if (active > 0) {
            --active;
            std::cout << "Цех остановлен.\n";
        } else {
            std::cout << "Нет запущенных цехов.\n";
        }
    }
}

std::ofstream& operator<<(std::ofstream& file, const Station& station) {
    file << station.id << '\n'
         << station.name << '\n'
         << station.workshops << '\n'
         << station.active << '\n'
         << station.stationClass << '\n';
    return file;
}

std::ifstream& operator>>(std::ifstream& file, Station& station) {
    file >> station.id;
    std::getline(file >> std::ws, station.name);
    file >> station.workshops >> station.active >> station.stationClass;

    if (!file || station.id < 1 || station.id == INT_MAX || station.workshops < 1
        || station.active < 0 || station.active > station.workshops
        || station.stationClass < 1 || station.stationClass > 3) {
        file.setstate(std::ios::failbit);
        return file;
    }

    Station::nextId = std::max(Station::nextId, station.id + 1);
    return file;
}
