#include <iostream>
#include <chrono>
#include "DataLoader.h"
#include "DoubleList.h"

using namespace std;
using namespace std::chrono;

double ms(steady_clock::time_point a, steady_clock::time_point b) {
    return duration<double, milli>(b - a).count();
}

int main() {
    cout << "===== Doubly Linked List =====\n";
    auto stories = loadStories("data/stories_random_100000.csv", 100000);
    if (stories.empty()) {
        cout << "Dataset not found. Run data_scripts/generate_stories.py first.\n";
        return 1;
    }

    StoryDList list;
    auto t1 = steady_clock::now();
    for (const Story& s : stories) list.postStory(s);
    auto t2 = steady_clock::now();
    cout << "Posted " << list.getSize() << " stories in " << ms(t1, t2) << " ms\n";
    cout << "Memory: " << list.memoryBytes() / (1024.0 * 1024.0) << " MB\n";

    // Find a story and add a view
    int targetId = stories[99999].storyId;
    list.resetComparisons();
    DNode* found = list.findById(targetId);
    cout << "Find story " << targetId << ": " << (found ? "found" : "not found")
         << ", comparisons " << list.comparisons << "\n";
    int before = found->story.views;
    list.addView(targetId);
    cout << "Views: " << before << " -> " << found->story.views << "\n";

    // Next and previous navigation for one user
    int userId = stories[0].userId;
    cout << "User " << userId << " has " << list.countUserStories(userId) << " stories\n";
    list.printUserStories(userId, 3);

    DNode* first = list.findById(stories[0].storyId);
    list.resetComparisons();
    DNode* nx = list.nextOfUser(first);
    if (nx != nullptr) {
        cout << "Next of story " << first->story.storyId << " is " << nx->story.storyId
             << " (comparisons " << list.comparisons << ")\n";
        list.resetComparisons();
        DNode* pv = list.previousOfUser(nx);
        cout << "Previous of story " << nx->story.storyId << " is "
             << (pv ? pv->story.storyId : -1)
             << " (comparisons " << list.comparisons << ")\n";
    }

    // Delete by ID
    int sizeBefore = list.getSize();
    list.deleteById(targetId);
    cout << "Delete: size " << sizeBefore << " -> " << list.getSize() << "\n";

    // Expiry (current time = end of the 72 hour window)
    t1 = steady_clock::now();
    int removed = list.deleteExpired(4320);
    t2 = steady_clock::now();
    cout << "Expired " << removed << " stories in " << ms(t1, t2) << " ms, "
         << list.getSize() << " left\n";

    return 0;
}