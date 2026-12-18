#pragma once
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "Adapters.h"

// ===== Benchmark settings =====
const int NOW_MINUTES = 4320;   // "current time" = end of the 72 hour window
const int USER_COUNT  = 5000;   // number of different users in the dataset
const int FIND_OPS    = 1000;   // find-by-ID operations
const int USER_OPS    = 500;    // user search operations
const int NAV_OPS     = 500;    // next/previous operations
const int MIXED_OPS   = 10000;  // mixed stress operations
const int DELETE_OPS  = 500;    // delete-by-ID operations

// Small random number generator (same numbers on every run and every PC)
struct SimpleRandom {
    unsigned long long state;
    SimpleRandom(unsigned long long seed) : state(seed) {}
    int next(int limit) {                       // number from 0 to limit-1
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        return (int)((state >> 33) % (unsigned long long)limit);
    }
};

inline double elapsedMs(std::chrono::steady_clock::time_point a,
                        std::chrono::steady_clock::time_point b) {
    return std::chrono::duration<double, std::milli>(b - a).count();
}

// Sort stories by post time (used to make the "sorted order" dataset)
inline void sortByTime(std::vector<Story>& v) {
    std::sort(v.begin(), v.end(), [](const Story& a, const Story& b) {
        if (a.postTime != b.postTime) return a.postTime < b.postTime;
        return a.storyId < b.storyId;
    });
}

// Write one result line into the CSV file
inline void writeRow(std::ofstream& csv, const std::string& structure,
                     const std::string& order, int n, const std::string& op,
                     long long ops, double timeMs, long long comparisons,
                     const std::string& memoryMb, const std::string& height) {
    csv << structure << "," << order << "," << n << "," << op << "," << ops << ","
        << timeMs << "," << comparisons << "," << memoryMb << "," << height << "\n";
}

// Run the complete benchmark for ONE structure type on ONE dataset
template <class T>
void benchmarkStructure(const std::string& name, const std::string& order,
                        const std::vector<Story>& data, std::ofstream& csv) {
    using namespace std::chrono;
    int n = (int)data.size();
    T s;
    steady_clock::time_point t1, t2;

    // 1) Insert all stories
    s.resetComparisons();
    t1 = steady_clock::now();
    for (const Story& st : data) s.postStory(st);
    t2 = steady_clock::now();
    double memMb = s.memoryBytes() / (1024.0 * 1024.0);
    int h = treeHeight(s);
    writeRow(csv, name, order, n, "insert_all", n, elapsedMs(t1, t2), s.comparisons,
             std::to_string(memMb), h >= 0 ? std::to_string(h) : "");

    // 2) Find by ID (and add a view)
    SimpleRandom rngFind(1);
    s.resetComparisons();
    t1 = steady_clock::now();
    for (int i = 0; i < FIND_OPS; i++) s.addView(data[rngFind.next(n)].storyId);
    t2 = steady_clock::now();
    writeRow(csv, name, order, n, "find_by_id", FIND_OPS, elapsedMs(t1, t2), s.comparisons, "", "");

    // 3) Count stories of a user
    SimpleRandom rngUser(2);
    s.resetComparisons();
    t1 = steady_clock::now();
    for (int i = 0; i < USER_OPS; i++) s.countUserStories(1 + rngUser.next(USER_COUNT));
    t2 = steady_clock::now();
    writeRow(csv, name, order, n, "user_search", USER_OPS, elapsedMs(t1, t2), s.comparisons, "", "");

    // 4) Next / previous navigation (not supported by the Queue)
    if (supportsRandomAccess(s)) {
        SimpleRandom rngNav(3);
        s.resetComparisons();
        t1 = steady_clock::now();
        for (int i = 0; i < NAV_OPS; i++) {
            int nx, pv;
            getNeighbors(s, data[rngNav.next(n)].storyId, nx, pv);
        }
        t2 = steady_clock::now();
        writeRow(csv, name, order, n, "next_prev", NAV_OPS, elapsedMs(t1, t2), s.comparisons, "", "");
    }

    // 5) Mixed stress test: 50% add view, 30% post story, 20% user count
    SimpleRandom rngMix(4);
    int newId = 1000000;
    s.resetComparisons();
    t1 = steady_clock::now();
    for (int i = 0; i < MIXED_OPS; i++) {
        int r = rngMix.next(10);
        if (r < 5) {
            s.addView(data[rngMix.next(n)].storyId);
        } else if (r < 8) {
            Story ns;
            ns.storyId = newId++;
            ns.userId = 1 + rngMix.next(USER_COUNT);
            ns.postTime = NOW_MINUTES;           // new stories are posted "now"
            ns.views = 0;
            ns.status = 'A';
            s.postStory(ns);
        } else {
            s.countUserStories(1 + rngMix.next(USER_COUNT));
        }
    }
    t2 = steady_clock::now();
    writeRow(csv, name, order, n, "mixed_10000", MIXED_OPS, elapsedMs(t1, t2), s.comparisons, "", "");

    // 6) Delete by ID (not supported by the Queue)
    if (supportsRandomAccess(s)) {
        SimpleRandom rngDel(5);
        s.resetComparisons();
        t1 = steady_clock::now();
        for (int i = 0; i < DELETE_OPS; i++) removeStory(s, data[rngDel.next(n)].storyId);
        t2 = steady_clock::now();
        writeRow(csv, name, order, n, "delete_by_id", DELETE_OPS, elapsedMs(t1, t2), s.comparisons, "", "");
    }

    // 7) Delete expired stories (the "ops" column shows how many were removed)
    s.resetComparisons();
    t1 = steady_clock::now();
    int removed = s.deleteExpired(NOW_MINUTES);
    t2 = steady_clock::now();
    writeRow(csv, name, order, n, "expire_24h", removed, elapsedMs(t1, t2), s.comparisons, "", "");
}

// Run all five structures for every size and both input orders
inline void runBenchmark(const std::vector<Story>& all, const std::vector<int>& sizes,
                         const std::string& csvPath) {
    std::ofstream csv(csvPath, std::ios::app);
    if (!csv.is_open()) {
        std::cout << "Cannot open " << csvPath << " (does the benchmarks folder exist?)\n";
        return;
    }
    csv.seekp(0, std::ios::end);
    if (csv.tellp() == 0) {
        csv << "structure,order,N,operation,ops,time_ms,comparisons,memory_mb,bst_height\n";
    }
    csv << std::fixed << std::setprecision(3);

    const char* orders[2] = { "random", "sorted" };
    for (int o = 0; o < 2; o++) {
        for (int n : sizes) {
            if (n > (int)all.size()) continue;
            std::vector<Story> data(all.begin(), all.begin() + n);
            if (o == 1) sortByTime(data);

            std::cout << "Running: order = " << orders[o] << ", N = " << n << " ...\n";
            benchmarkStructure<StoryArray>("DynamicArray", orders[o], data, csv);
            benchmarkStructure<StoryList>("SinglyLinkedList", orders[o], data, csv);
            benchmarkStructure<StoryDList>("DoublyLinkedList", orders[o], data, csv);
            benchmarkStructure<StoryQueue>("Queue", orders[o], data, csv);
            benchmarkStructure<StoryBST>("BST", orders[o], data, csv);
            csv.flush();
        }
    }
    std::cout << "Benchmark finished. Results saved in " << csvPath << "\n";
}