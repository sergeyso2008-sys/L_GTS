#pragma once

#include "pipe.hpp"
#include "station.hpp"

#include <filesystem>
#include <unordered_map>
#include <vector>
#include <set>
#include <string>

class Network {
    std::unordered_map<int, Pipe> pipes;
    std::unordered_map<int, Station> stations;

public:
    const std::unordered_map<int, Pipe>& getPipes() const { return pipes; }
    const std::unordered_map<int, Station>& getStations() const { return stations; }
    const Pipe& getPipe(int id) const { return pipes.at(id); }
    const Station& getStation(int id) const { return stations.at(id); }
    bool hasPipe(int id) const { return pipes.contains(id); }
    bool hasStation(int id) const { return stations.contains(id); }

    void addPipe(const Pipe& pipe);
    void addStation(const Station& station);
    void print() const;

    void editPipes(const std::set<int>& ids, bool repair);
    void editStation(int id);
    void deletePipes(const std::set<int>& ids);
    void deleteStation(int id);

    int findFreePipe(int diameter) const;
    bool connect(int pipeId, int outId, int inId);
    bool disconnect(int pipeId);
    bool topologicalSort(std::vector<int>& result) const;
    bool findShortestPath(int startId, int endId, long long& length, std::vector<int>& path) const;
    bool findMaxFlow(int sourceId, int sinkId, long long& flow) const;

    bool save(const std::filesystem::path& path) const;
    bool load(const std::filesystem::path& path);
};
