#include "network.hpp"
#include "utils.hpp"
#include "logger.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <vector>

#include <windows.h>

void addPipe(Network& net) {
    Pipe pipe;
    std::cin >> pipe;
    net.addPipe(pipe);
    std::cout << "ID трубы: " << pipe.getId() << '\n';
}

void addStation(Network& net) {
    Station station;
    std::cin >> station;
    net.addStation(station);
    std::cout << "ID КС: " << station.getId() << '\n';
}

void editPipe(Network& net) {
    int id = readInt("ID трубы: ", 0);

    if (!net.hasPipe(id)) {
        std::cout << "Нет трубы с таким ID.\n";
        return;
    }

    bool repair = readInt("В ремонте? 1 — да, 0 — нет: ", 0, 1) == 1;
    net.editPipes({id}, repair);
    std::cout << net.getPipe(id);
}

void editStation(Network& net) {
    int id = readInt("ID КС: ", 0);

    if (!net.hasStation(id)) {
        std::cout << "Нет КС с таким ID.\n";
        return;
    }

    net.editStation(id);
    std::cout << net.getStation(id);
}

void deletePipe(Network& net) {
    int id = readInt("ID трубы: ", 0);

    if (!net.hasPipe(id)) {
        std::cout << "Нет трубы с таким ID.\n";
        return;
    }

    net.deletePipes({id});
    std::cout << "Труба удалена.\n";
}

void deleteStation(Network& net) {
    int id = readInt("ID КС: ", 0);

    if (!net.hasStation(id)) {
        std::cout << "Нет КС с таким ID.\n";
        return;
    }

    net.deleteStation(id);
    std::cout << "КС удалена.\n";
}

bool checkPipeByName(const Pipe& pipe, std::string param) {
    return pipe.getName().find(param) != std::string::npos;
}

bool checkPipeByRepair(const Pipe& pipe, bool param) {
    return pipe.getRepair() == param;
}

bool checkStationByName(const Station& station, std::string param) {
    return station.getName().find(param) != std::string::npos;
}

bool checkStationByIdle(const Station& station, double param) {
    return station.idlePercent() >= param;
}

std::set<int> searchPipes(const Network& net) {
    int filter = readInt("Поиск труб: 1 — по названию, 2 — по ремонту: ", 1, 2);

    if (filter == 1) {
        std::string name = readLine("Часть названия: ");
        return findByFilter(net.getPipes(), checkPipeByName, name);
    }

    bool repair = readInt("1 — в ремонте, 0 — в работе: ", 0, 1) == 1;
    return findByFilter(net.getPipes(), checkPipeByRepair, repair);
}

std::set<int> searchStations(const Network& net) {
    int filter = readInt("Поиск КС: 1 — по названию, 2 — по проценту незанятых цехов: ", 1, 2);

    if (filter == 1) {
        std::string name = readLine("Часть названия: ");
        return findByFilter(net.getStations(), checkStationByName, name);
    }

    double percent = readInt("Минимальный процент незанятых цехов (0–100): ", 0, 100);
    return findByFilter(net.getStations(), checkStationByIdle, percent);
}

void printPipes(const Network& net, const std::set<int>& ids) {
    if (ids.empty())
        std::cout << "Трубы не найдены.\n";

    for (int id : ids)
        std::cout << net.getPipe(id);
}

void printStations(const Network& net, const std::set<int>& ids) {
    if (ids.empty())
        std::cout << "КС не найдены.\n";

    for (int id : ids)
        std::cout << net.getStation(id);
}

void batchEditPipes(Network& net) {
    std::set<int> found = searchPipes(net);
    printPipes(net, found);
    if (found.empty())
        return;

    int choice = readInt("1 — все найденные, 2 — выбрать по ID: ", 1, 2);
    std::set<int> chosen = found;
    if (choice == 2)
        chosen = chooseIds(found);

    if (chosen.empty()) {
        std::cout << "Ничего не выбрано.\n";
        return;
    }

    int action = readInt("1 — убрать из ремонта, 2 — отправить в ремонт, 3 — удалить: ", 1, 3);
    if (action == 3)
        net.deletePipes(chosen);
    else
        net.editPipes(chosen, action == 2);

    std::cout << "Обработано труб: " << chosen.size() << '\n';
}

void connectStations(Network& net) {
    int outId = readInt("ID КС, откуда выходит труба: ", 0);
    if (!net.hasStation(outId)) {
        std::cout << "Нет КС с таким ID.\n";
        return;
    }

    int inId = readInt("ID КС, куда входит труба: ", 0);
    if (!net.hasStation(inId)) {
        std::cout << "Нет КС с таким ID.\n";
        return;
    }

    int diameter = readInt("Диаметр трубы (500, 700, 1000, 1400): ", 500, 1400);
    while (std::cin && diameter != 500 && diameter != 700 && diameter != 1000 && diameter != 1400)
        diameter = readInt("Допустимые диаметры 500, 700, 1000, 1400: ", 500, 1400);

    int pipeId = net.findFreePipe(diameter);
    if (pipeId == -1) {
        std::cout << "Нет свободной трубы такого диаметра.\n";
        if (!readInt("Создать трубу? 1 — да, 0 — нет: ", 0, 1))
            return;

        std::string name = readLine("Километровая отметка (название): ");
        int length = readInt("Длина в км (> 0): ", 1);
        bool repair = readInt("В ремонте? 1 — да, 0 — нет: ", 0, 1) == 1;

        Pipe pipe(name, length, diameter, repair);
        net.addPipe(pipe);
        pipeId = pipe.getId();

        if (repair) {
            std::cout << "Труба создана, но не подключена, так как она в ремонте.\n";
            return;
        }
    }

    if (net.connect(pipeId, outId, inId))
        std::cout << net.getPipe(pipeId);
    else
        std::cout << "Не удалось соединить КС.\n";
}

void disconnectPipe(Network& net) {
    int id = readInt("ID трубы: ", 0);

    if (net.disconnect(id))
        std::cout << "Труба отключена.\n";
    else
        std::cout << "Эта труба не подключена к сети.\n";
}

void topologicalSort(const Network& net) {
    std::vector<int> result;
    if (!net.topologicalSort(result)) {
        std::cout << "Сортировка невозможна, в сети есть цикл.\n";
        return;
    }

    std::cout << "Топологическая сортировка КС:";
    for (int id : result)
        std::cout << ' ' << id;
    std::cout << '\n';
}

void findShortestPath(const Network& net) {
    int startId = readInt("ID начальной КС: ", 0);
    int endId = readInt("ID конечной КС: ", 0);

    long long length = 0;
    std::vector<int> path;
    if (!net.findShortestPath(startId, endId, length, path)) {
        std::cout << "Путь не найден.\n";
        return;
    }

    std::cout << "Маршрут: " << path.front();
    for (std::size_t i = 1; i < path.size(); ++i)
        std::cout << " -> " << path[i];
    std::cout << "\nДлина: " << length << " км\n";
}

void findMaxFlow(const Network& net) {
    int sourceId = readInt("ID истока (начальной КС): ", 0);
    int sinkId = readInt("ID стока (конечной КС): ", 0);

    if (sourceId == sinkId) {
        std::cout << "Исток и сток не могут совпадать.\n";
        return;
    }

    long long flow = 0;
    if (!net.findMaxFlow(sourceId, sinkId, flow)) {
        std::cout << "Не удалось рассчитать поток.\n";
        return;
    }

    std::cout << "Максимальный поток: " << flow << " м³/ч\n";
}

void save(const Network& net) {
    std::string name = readLine("Имя файла: ");

    if (net.save(name))
        std::cout << "Данные сохранены.\n";
    else
        std::cout << "Ошибка записи файла.\n";
}

void load(Network& net) {
    std::string name = readLine("Имя файла: ");

    if (net.load(name))
        std::cout << "Данные загружены.\n";
    else
        std::cout << "Ошибка чтения файла.\n";
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    std::filesystem::create_directories("logs");

    std::ofstream logfile("logs/log_" + getTimestamp() + ".txt");
    Logger logger(std::cerr);
    if (logfile)
        logger.redirect(logfile);

    Network net;

    while (std::cin) {
        std::cout << "\n1. Добавить трубу\n2. Добавить КС\n3. Показать объекты\n"
                     "4. Редактировать трубу\n5. Редактировать КС\n"
                     "6. Сохранить\n7. Загрузить\n8. Удалить трубу\n9. Удалить КС\n"
                     "10. Поиск труб\n11. Поиск КС\n12. Пакетное редактирование труб\n"
                     "13. Соединить КС\n14. Отключить трубу\n15. Топологическая сортировка\n"
                     "16. Кратчайший путь\n17. Максимальный поток\n0. Выход\n";

        switch (readInt("Выбор: ", 0, 17)) {
            case 1:
                addPipe(net);
                break;
            case 2:
                addStation(net);
                break;
            case 3:
                net.print();
                break;
            case 4:
                editPipe(net);
                break;
            case 5:
                editStation(net);
                break;
            case 6:
                save(net);
                break;
            case 7:
                load(net);
                break;
            case 8:
                deletePipe(net);
                break;
            case 9:
                deleteStation(net);
                break;
            case 10:
                printPipes(net, searchPipes(net));
                break;
            case 11:
                printStations(net, searchStations(net));
                break;
            case 12:
                batchEditPipes(net);
                break;
            case 13:
                connectStations(net);
                break;
            case 14:
                disconnectPipe(net);
                break;
            case 15:
                topologicalSort(net);
                break;
            case 16:
                findShortestPath(net);
                break;
            case 17:
                findMaxFlow(net);
                break;
            case 0:
                return 0;
        }
    }
}
