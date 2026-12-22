#include <climits>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

struct Pipe {
    std::string name;
    int length{};
    int diameter{};
    bool inRepair{};
};

struct Station {
    std::string name;
    int workshops{};
    int active{};
    int stationClass{};
};

int readInt(const std::string& prompt, int min, int max = INT_MAX) {
    std::string line;

    std::cout << prompt;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        int value;
        char extra;

        if (!(input >> value) || input >> extra) {
            std::cout << "Введите целое число.\n";
        } else if (value < min || value > max) {
            std::cout << "Число вне допустимого диапазона.\n";
        } else {
            return value;
        }

        std::cout << prompt;
    }

    return 0;
}

Pipe readPipe() {
    Pipe pipe;

    std::cout << "Километровая отметка (название): ";
    std::getline(std::cin >> std::ws, pipe.name);

    pipe.length = readInt("Длина в км (> 0): ", 1);
    pipe.diameter = readInt("Диаметр в мм (> 0): ", 1);
    pipe.inRepair = readInt("В ремонте? 1 — да, 0 — нет: ", 0, 1) == 1;
    return pipe;
}

Station readStation() {
    Station station;

    std::cout << "Название КС: ";
    std::getline(std::cin >> std::ws, station.name);

    station.workshops = readInt("Количество цехов (> 0): ", 1);
    station.active = readInt("Цехов в работе: ", 0, station.workshops);
    station.stationClass = readInt("Класс КС (> 0): ", 1);
    return station;
}

void printPipe(const Pipe& pipe) {
    if (pipe.name.empty()) {
        std::cout << "Труба не добавлена.\n";
        return;
    }

    std::cout << "Труба: " << pipe.name << ", " << pipe.length << " км, "
              << pipe.diameter << " мм, " << (pipe.inRepair ? "в ремонте" : "в работе") << '\n';
}

void printStation(const Station& station) {
    if (station.name.empty()) {
        std::cout << "КС не добавлена.\n";
        return;
    }

    std::cout << "КС: " << station.name << ", класс " << station.stationClass
              << ", цехов в работе: " << station.active << " из " << station.workshops << '\n';
}

void editPipe(Pipe& pipe) {
    if (pipe.name.empty()) {
        std::cout << "Сначала добавьте трубу.\n";
        return;
    }

    pipe.inRepair = !pipe.inRepair;
    printPipe(pipe);
}

void editStation(Station& station) {
    if (station.name.empty()) {
        std::cout << "Сначала добавьте КС.\n";
        return;
    }

    int action = readInt("1 — запустить цех, 2 — остановить, 0 — назад: ", 0, 2);
    if (action == 0)
        return;

    if (action == 1 && station.active == station.workshops)
        std::cout << "Все цеха уже работают.\n";
    else if (action == 2 && station.active == 0)
        std::cout << "Все цеха уже остановлены.\n";
    else if (action == 1)
        ++station.active;
    else
        --station.active;

    printStation(station);
}

void savePipe(std::ofstream& file, const Pipe& pipe) {
    file << "Pipe " << pipe.name << '\n'
         << pipe.length << ' ' << pipe.diameter << ' ' << pipe.inRepair << '\n';
}

void saveStation(std::ofstream& file, const Station& station) {
    file << "Station " << station.name << '\n'
         << station.workshops << ' ' << station.active << ' ' << station.stationClass << '\n';
}

void save(const Pipe& pipe, const Station& station) {
    if (pipe.name.empty() && station.name.empty()) {
        std::cout << "Нет данных для сохранения.\n";
        return;
    }

    std::ofstream file("data.txt");
    if (!pipe.name.empty())
        savePipe(file, pipe);
    if (!station.name.empty())
        saveStation(file, station);

    file.close();
    std::cout << (file ? "Сохранено в data.txt.\n" : "Ошибка записи data.txt.\n");
}

bool readValues(std::ifstream& file, int& first, int& second, int& third) {
    std::string line;
    std::getline(file, line);
    std::istringstream input(line);
    char extra;

    return input >> first && input.peek() == ' '
        && input >> second && input.peek() == ' '
        && input >> third && !(input >> extra);
}

bool loadPipe(std::ifstream& file, Pipe& pipe) {
    int repair;
    if (!readValues(file, pipe.length, pipe.diameter, repair))
        return false;

    if (pipe.length <= 0 || pipe.diameter <= 0 || (repair != 0 && repair != 1))
        return false;

    pipe.inRepair = repair == 1;
    return true;
}

bool loadStation(std::ifstream& file, Station& station) {
    if (!readValues(file, station.workshops, station.active, station.stationClass))
        return false;

    return station.workshops > 0 && station.stationClass > 0
        && station.active >= 0 && station.active <= station.workshops;
}

bool load(Pipe& pipe, Station& station) {
    std::ifstream file("data.txt");
    Pipe newPipe;
    Station newStation;
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream header(line);
        std::string type, name;
        header >> type;
        std::getline(header >> std::ws, name);
        if (name.empty())
            return false;

        if (type == "Pipe" && newPipe.name.empty()) {
            newPipe.name = name;
            if (!loadPipe(file, newPipe))
                return false;
        } else if (type == "Station" && newStation.name.empty()) {
            newStation.name = name;
            if (!loadStation(file, newStation))
                return false;
        } else {
            return false;
        }
    }

    if (newPipe.name.empty() && newStation.name.empty())
        return false;

    pipe = newPipe;
    station = newStation;
    return true;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    Pipe pipe;
    Station station;

    while (std::cin) {
        std::cout << "\n1. Добавить трубу\n2. Добавить КС\n3. Показать объекты\n"
                     "4. Изменить статус ремонта трубы\n5. Запустить или остановить цех\n"
                     "6. Сохранить\n7. Загрузить\n0. Выход\n";

        switch (readInt("Выбор: ", 0, 7)) {
            case 0:
                return 0;
            case 1:
                if (pipe.name.empty() || readInt("Заменить трубу? 1 — да, 0 — нет: ", 0, 1))
                    pipe = readPipe();
                break;
            case 2:
                if (station.name.empty() || readInt("Заменить КС? 1 — да, 0 — нет: ", 0, 1))
                    station = readStation();
                break;
            case 3:
                printPipe(pipe);
                printStation(station);
                break;
            case 4:
                editPipe(pipe);
                break;
            case 5:
                editStation(station);
                break;
            case 6:
                save(pipe, station);
                break;
            case 7:
                std::cout << (load(pipe, station) ? "Данные загружены.\n" : "Не удалось загрузить data.txt.\n");
                break;
        }
    }
}
