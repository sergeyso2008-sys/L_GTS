#include "utils.hpp"

#include <chrono>
#include <format>
#include <iostream>
#include <sstream>

std::string readLine(const std::string& prompt) {
    std::cout << prompt;

    std::string value;
    if (std::getline(std::cin >> std::ws, value))
        std::cerr << value << '\n';

    return value;
}

int readInt(const std::string& prompt, int min, int max) {
    while (std::cin) {
        std::string line = readLine(prompt);
        
        if (!std::cin)
            return 0;

        std::istringstream input(line);
        int value;
        char extra;

        if (!(input >> value) || input >> extra)
            std::cout << "Введите целое число.\n";
        else if (value < min || value > max)
            std::cout << "Число вне допустимого диапазона.\n";
        else
            return value;
    }

    return 0;
}

std::set<int> chooseIds(const std::set<int>& found) {
    std::set<int> chosen;

    while (std::cin) {
        int id = readInt("ID из найденных (0 — закончить): ", 0);
        if (id == 0)
            break;

        if (!found.contains(id))
            std::cout << "Этого ID нет среди найденных.\n";
        else if (chosen.contains(id))
            std::cout << "Этот ID уже выбран.\n";
        else
            chosen.insert(id);
    }

    return chosen;
}

std::string getTimestamp() {
    return std::format("{:%d_%m_%Y_%H_%M_%S}", std::chrono::system_clock::now());
}
