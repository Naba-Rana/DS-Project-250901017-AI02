#include <iostream>
#include <chrono>
#include "DataLoader.h"
#include "DynamicArray.h"

using namespace std;
using namespace std::chrono;

// Helper: returns milliseconds between two time points
double ms(steady_clock::time_point a, steady_clock::time_point b) {
    return duration<double, milli>(b - a).count();
}

int main() {
    auto stories = loadStories("data/stories_random_100000.csv", 100000);
    if (stories.empty()) {
        cout << "Dataset not found. Run data_scripts/generate_stories.py first.\n";
        return 1;
    }

    StoryArray arr;

    // Test 1: post all stories
    auto t1 = steady_clock::now();
    for (const Story& s : stories) arr.postStory(s);
    auto t2 = steady_clock::now();
    cout << "Posted " << arr.getSize() << " stories in " << ms(t1, t2) << " ms\n";
    cout << "Capacity: " << arr.getCapacity()
         << ", memory: " << arr.memoryBytes() / (1024.0 * 1024.0) << " MB\n";

    // Test 2: find by ID
    int targetId = stories[99999].storyId;
    arr.resetComparisons();
    t1 = steady_clock::now();
    int pos = arr.findIndexById(targetId);
    t2 = steady_clock::now();
    cout << "Find story " << targetId << " -> position " << pos
         << ", comparisons " << arr.comparisons << ", " << ms(t1, t2) << " ms\n";

    // Test 3: add a view
    int before = arr.getAt(pos).views;
    arr.addView(targetId);
    cout << "Views: " << before << " -> " << arr.getAt(pos).views << "\n";

    // Test 4: stories of one user and next/previous
    cout << "User 1 has " << arr.countUserStories(1) << " stories\n";
    arr.printUserStories(1, 3);
    int next = arr.nextOfUser(0);
    cout << "Next story of the user at position 0: position " << next << "\n";
    cout << "Previous story of that story: position " << arr.previousOfUser(next) << "\n";

    // Test 5: delete by ID
    int sizeBefore = arr.getSize();
    arr.deleteById(targetId);
    cout << "Delete: size " << sizeBefore << " -> " << arr.getSize() << "\n";

    // Test 6: expire old stories (current time = end of the 72 hour window)
    t1 = steady_clock::now();
    int removed = arr.deleteExpired(4320);
    t2 = steady_clock::now();
    cout << "Expired " << removed << " stories in " << ms(t1, t2) << " ms, "
         << arr.getSize() << " left\n";

    return 0;
}