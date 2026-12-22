#pragma once

#include <climits>
#include <limits>
#include <unordered_map>
#include <set>
#include <string>
#include <tuple>
#include <vector>

std::string readLine(const std::string& prompt);
int readInt(const std::string& prompt, int min, int max = INT_MAX);
std::set<int> chooseIds(const std::set<int>& found);

std::string getTimestamp();

using Edges = std::vector<std::tuple<int, int, int>>;
constexpr long long INF = std::numeric_limits<long long>::max() / 4;

struct PathResult {
    std::vector<int> path;
    long long distance = INF;
};

struct Edge {
    int from;
    int to;
    long long capacity;
};

struct Graph {
    int n;
    std::vector<Edge> edges;
};

PathResult dijkstra(int n, const Edges& edges, int start, int finish);
long long maxFlow(const Graph& graph, int source, int sink);

template<typename Obj, typename T>
using Filter = bool (*)(const Obj& obj, T param);

template<typename Obj, typename T>
std::set<int> findByFilter(const std::unordered_map<int, Obj>& objects, Filter<Obj, T> filter, T param) {
    std::set<int> result;
    for (const auto& [id, obj] : objects) {
        if (filter(obj, param))
            result.insert(id);
    }
    return result;
}
