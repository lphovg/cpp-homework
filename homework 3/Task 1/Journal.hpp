#pragma once
#include <iostream>
#include <vector>
#include <utility>
#include <string>
#include "Errors.hpp"

class Journal {
private:
    std::vector<std::pair<long long, long long>> data;
public:
    ~Journal() = default;
    void Add(const long long& id, const long long& score) {
        if (score >= 0 && score <= 10) {
            data.push_back({id, score});
        } else {
            throw RangeError();
        }
    }
    void Undo() {
        if (data.size() != 0) {
            data.pop_back();
        } else {
            throw StateError();
        }
    }
    std::string List() const {
        std::string ans = "";
        if (data.size() == 0) {
            ans += "(empty)";
        } else {
            for (const auto& [id, score] : data) {
                ans += std::to_string(id) + ":" + std::to_string(score) + " ";
            }
            ans.pop_back();
        }
        return ans;
    }
    std::pair<long long, long long> BestScore() {
        if (data.size() == 0) {
            throw CompareError();
        }
        std::pair<long long, long long> ans = data[0];
        for (const auto& i : data) {
            if (i.second > ans.second) {
                ans = i;
            }
        }
        return ans;
    }
};