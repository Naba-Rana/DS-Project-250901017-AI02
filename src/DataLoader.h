#pragma once
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "Story.h"

// Reads the first 'limit' stories from a CSV file (used only for file I/O).
inline std::vector<Story> loadStories(const std::string& path, int limit) {
    std::vector<Story> out;
    std::ifstream file(path);
    if (!file.is_open()) return out;

    std::string line, f;
    std::getline(file, line);                      // skip header row
    while ((int)out.size() < limit && std::getline(file, line)) {
        std::stringstream ss(line);
        Story s;
        std::getline(ss, f, ','); s.storyId  = std::stoi(f);
        std::getline(ss, f, ','); s.userId   = std::stoi(f);
        std::getline(ss, f, ','); s.postTime = std::stoi(f);
        std::getline(ss, f, ','); s.views    = std::stoi(f);
        std::getline(ss, f, ','); s.status   = f[0];
        out.push_back(s);
    }
    return out;
}