#pragma once

#include <climits>
#include <unordered_map>
#include <set>
#include <string>

std::string readLine(const std::string& prompt);
int readInt(const std::string& prompt, int min, int max = INT_MAX);
std::set<int> chooseIds(const std::set<int>& found);

std::string getTimestamp();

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
