#include "network.hpp"
#include "utils.hpp"

#include <fstream>
#include <iostream>
#include <queue>

void Network::addPipe(const Pipe& pipe) {
    pipes.emplace(pipe.getId(), pipe);
}

void Network::addStation(const Station& station) {
    stations.emplace(station.getId(), station);
}

void Network::print() const {
    if (pipes.empty())
        std::cout << "Нет труб.\n";
    for (const auto& [id, pipe] : pipes)
        std::cout << pipe;

    if (stations.empty())
        std::cout << "Нет КС.\n";
    for (const auto& [id, station] : stations)
        std::cout << station;
}

void Network::editPipes(const std::set<int>& ids, bool repair) {
    for (int id : ids)
        pipes.at(id).edit(repair);
}

void Network::editStation(int id) {
    stations.at(id).edit();
}

void Network::deletePipes(const std::set<int>& ids) {
    for (int id : ids)
        pipes.erase(id);
}

void Network::deleteStation(int id) {
    for (auto& [pipeId, pipe] : pipes) {
        if (pipe.getStationOut() == id || pipe.getStationIn() == id)
            pipe.disconnect();
    }

    stations.erase(id);
}

int Network::findFreePipe(int diameter) const {
    for (const auto& [id, pipe] : pipes) {
        if (pipe.getDiameter() == diameter && pipe.isFree() && !pipe.getRepair())
            return id;
    }

    return -1;
}

bool Network::connect(int pipeId, int outId, int inId) {
    if (!pipes.contains(pipeId) || !stations.contains(outId) || !stations.contains(inId))
        return false;

    if (outId == inId)
        return false;

    pipes.at(pipeId).connect(outId, inId);
    return true;
}

bool Network::disconnect(int pipeId) {
    if (!pipes.contains(pipeId) || pipes.at(pipeId).isFree())
        return false;

    pipes.at(pipeId).disconnect();
    return true;
}

bool Network::topologicalSort(std::vector<int>& result) const {
    result.clear();

    std::unordered_map<int, int> inDegree;
    std::unordered_map<int, std::vector<int>> graph;

    // Отдельно стоящие КС тоже входят в сортировку
    for (const auto& [id, station] : stations)
        inDegree[id] = 0;

    for (const auto& [id, pipe] : pipes) {
        if (pipe.isFree())
            continue;

        ++inDegree[pipe.getStationIn()];
        graph[pipe.getStationOut()].push_back(pipe.getStationIn());
    }

    std::queue<int> queue;
    for (const auto& [id, degree] : inDegree) {
        if (degree == 0)
            queue.push(id);
    }

    while (!queue.empty()) {
        int id = queue.front();
        queue.pop();
        result.push_back(id);

        for (int next : graph[id]) {
            --inDegree[next];
            if (inDegree[next] == 0)
                queue.push(next);
        }
    }

    // Если есть цикл, часть КС не попадёт в результат
    return result.size() == inDegree.size();
}

bool Network::findShortestPath(int startId, int endId, long long& length, std::vector<int>& path) const {
    path.clear();

    if (!stations.contains(startId) || !stations.contains(endId))
        return false;

    // Алгоритм работает с номерами от 0 до n - 1
    std::vector<int> ids;
    std::unordered_map<int, int> indices;
    for (const auto& [id, station] : stations) {
        indices[id] = static_cast<int>(ids.size());
        ids.push_back(id);
    }

    Edges edges;
    for (const auto& [id, pipe] : pipes) {
        if (pipe.isAvailable() && stations.contains(pipe.getStationOut()) && stations.contains(pipe.getStationIn()))
            edges.push_back({indices.at(pipe.getStationOut()), indices.at(pipe.getStationIn()), pipe.getLength()});
    }

    PathResult result = dijkstra(static_cast<int>(ids.size()), edges, indices.at(startId), indices.at(endId));
    if (result.path.empty())
        return false;

    for (int index : result.path)
        path.push_back(ids[index]);

    length = result.distance;
    return true;
}

bool Network::findMaxFlow(int sourceId, int sinkId, long long& flow) const {
    if (!stations.contains(sourceId) || !stations.contains(sinkId) || sourceId == sinkId)
        return false;

    std::unordered_map<int, int> indices;
    int index = 0;
    for (const auto& [id, station] : stations)
        indices[id] = index++;

    Graph graph{index, {}};
    for (const auto& [id, pipe] : pipes) {
        if (pipe.isAvailable() && stations.contains(pipe.getStationOut()) && stations.contains(pipe.getStationIn()))
            graph.edges.push_back({indices.at(pipe.getStationOut()), indices.at(pipe.getStationIn()), pipe.getCapacity()});
    }

    flow = maxFlow(graph, indices.at(sourceId), indices.at(sinkId));
    return true;
}

bool Network::save(const std::filesystem::path& path) const {
    std::ofstream file(path);
    if (!file)
        return false;

    file << pipes.size() << '\n';
    for (const auto& [id, pipe] : pipes)
        file << pipe;

    file << stations.size() << '\n';
    for (const auto& [id, station] : stations)
        file << station;

    file.close();
    return !file.fail();
}

bool Network::load(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file)
        return false;

    pipes.clear();
    stations.clear();
    Pipe::resetNextId();
    Station::resetNextId();

    int count;
    if (!(file >> count) || count < 0)
        return false;

    for (int i = 0; i < count; ++i) {
        Pipe pipe;
        if (!(file >> pipe) || !pipes.emplace(pipe.getId(), pipe).second)
            return false;
    }

    if (!(file >> count) || count < 0)
        return false;

    for (int i = 0; i < count; ++i) {
        Station station;
        if (!(file >> station) || !stations.emplace(station.getId(), station).second)
            return false;
    }

    return true;
}
