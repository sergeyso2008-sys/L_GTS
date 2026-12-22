#include "utils.hpp"

#include <algorithm>
#include <chrono>
#include <format>
#include <functional>
#include <iostream>
#include <queue>
#include <sstream>
#include <utility>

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

PathResult dijkstra(int n, const Edges& edges, int start, int finish) {
    std::vector<std::vector<std::pair<int, int>>> graph(n);

    for (const auto& [u, v, w] : edges)
        graph[u].push_back({v, w});

    std::vector<long long> dist(n, INF);
    std::vector<int> parent(n, -1);

    using Node = std::pair<long long, int>;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d != dist[u])
            continue;
        if (u == finish)
            break;

        for (const auto& [v, w] : graph[u]) {
            if (d <= INF - w && d + w < dist[v]) {
                dist[v] = d + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[finish] == INF)
        return {};

    std::vector<int> path;
    for (int v = finish; v != -1; v = parent[v])
        path.push_back(v);

    std::reverse(path.begin(), path.end());

    return {path, dist[finish]};
}

long long dijkstraWidest(int n, int source, int sink,
                         const std::vector<std::vector<long long>>& residual, std::vector<int>& parent) {
    std::vector<bool> visited(n, false);
    std::vector<long long> widest(n, 0);

    for (int vertex = 0; vertex < n; ++vertex) {
        widest[vertex] = residual[source][vertex];
        if (residual[source][vertex] > 0)
            parent[vertex] = source;
    }
    widest[source] = LLONG_MAX;
    visited[source] = true;

    for (int iteration = 0; iteration < n; ++iteration) {
        long long maxCapacity = 0;
        int current = -1;

        for (int vertex = 0; vertex < n; ++vertex) {
            if (!visited[vertex] && widest[vertex] > maxCapacity) {
                maxCapacity = widest[vertex];
                current = vertex;
            }
        }

        if (current == -1)
            break;
        visited[current] = true;

        if (current == sink)
            break;

        for (int vertex = 0; vertex < n; ++vertex) {
            long long candidate = std::min(widest[current], residual[current][vertex]);
            if (!visited[vertex] && candidate > widest[vertex]) {
                widest[vertex] = candidate;
                parent[vertex] = current;
            }
        }
    }

    return widest[sink];
}

long long maxFlow(const Graph& graph, int source, int sink) {
    if (source == sink || graph.n <= 0)
        return 0;

    std::vector<std::vector<long long>> residual(graph.n, std::vector<long long>(graph.n, 0));

    for (const auto& edge : graph.edges) {
        if (edge.capacity > 0)
            residual[edge.from][edge.to] += edge.capacity;
    }

    long long result = 0;
    std::vector<int> parent(graph.n, -1);

    while (true) {
        std::fill(parent.begin(), parent.end(), -1);
        long long pathFlow = dijkstraWidest(graph.n, source, sink, residual, parent);

        if (pathFlow == 0)
            break;

        result += pathFlow;

        int current = sink;
        while (current != source) {
            int previous = parent[current];
            residual[previous][current] -= pathFlow;
            residual[current][previous] += pathFlow;
            current = previous;
        }
    }

    return result;
}
