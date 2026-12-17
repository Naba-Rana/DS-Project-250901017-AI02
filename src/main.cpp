#include <iostream>
#include <chrono>
#include "DataLoader.h"
#include "SingleList.h"
#include "StoryQueue.h"

using namespace std;
using namespace std::chrono;

double ms(steady_clock::time_point a, steady_clock::time_point b) {
    return duration<double, milli>(b - a).count();
}

int main() {
    // ===== Singly Linked List test (random order dataset) =====
    cout << "===== Singly Linked List =====\n";
    auto stories = loadStories("data/stories_random_100000.csv", 100000);
    if (stories.empty()) {
        cout << "Dataset not found. Run data_scripts/generate_stories.py first.\n";
        return 1;
    }

    StoryList list;
    auto t1 = steady_clock::now();
    for (const Story& s : stories) list.postStory(s);
    auto t2 = steady_clock::now();
    cout << "Posted " << list.getSize() << " stories in " << ms(t1, t2) << " ms\n";
    cout << "Memory: " << list.memoryBytes() / (1024.0 * 1024.0) << " MB\n";

    int targetId = stories[99999].storyId;
    list.resetComparisons();
    t1 = steady_clock::now();
    SNode* found = list.findById(targetId);
    t2 = steady_clock::now();
    cout << "Find story " << targetId << ": " << (found ? "found" : "not found")
         << ", comparisons " << list.comparisons << ", " << ms(t1, t2) << " ms\n";

    int before = found->story.views;
    list.addView(targetId);
    cout << "Views: " << before << " -> " << found->story.views << "\n";

    int firstId = stories[0].storyId;
    cout << "User " << stories[0].userId << " has "
         << list.countUserStories(stories[0].userId) << " stories\n";
    Story* nx = list.nextOfUser(firstId);
    if (nx != nullptr) {
        cout << "Next story of story " << firstId << " is " << nx->storyId << "\n";
        Story* pv = list.previousOfUser(nx->storyId);
        cout << "Previous of that story is " << (pv ? pv->storyId : -1) << "\n";
    }

    int sizeBefore = list.getSize();
    list.deleteById(targetId);
    cout << "Delete: size " << sizeBefore << " -> " << list.getSize() << "\n";

    t1 = steady_clock::now();
    int removed = list.deleteExpired(4320);
    t2 = steady_clock::now();
    cout << "Expired " << removed << " stories in " << ms(t1, t2) << " ms, "
         << list.getSize() << " left\n";

             // ===== Queue test (SORTED dataset: stories arrive in time order) =====
    cout << "\n===== Queue =====\n";
    auto sortedStories = loadStories("data/stories_sorted_100000.csv", 100000);

    StoryQueue queue;
    t1 = steady_clock::now();
    for (const Story& s : sortedStories) queue.postStory(s);
    t2 = steady_clock::now();
    cout << "Posted " << queue.getSize() << " stories in " << ms(t1, t2) << " ms\n";
    cout << "Memory: " << queue.memoryBytes() / (1024.0 * 1024.0) << " MB\n";

    Story oldest;
    queue.peek(oldest);
    cout << "Oldest story: " << oldest.storyId << " (time " << oldest.postTime << ")\n";
    queue.dequeue(oldest);
    cout << "After dequeue, size = " << queue.getSize() << "\n";

    queue.resetComparisons();
    t1 = steady_clock::now();
    int expiredQ = queue.deleteExpired(4320);
    t2 = steady_clock::now();
    cout << "Expired " << expiredQ << " stories in " << ms(t1, t2) << " ms, "
         << queue.getSize() << " left, comparisons " << queue.comparisons << "\n";

    return 0;
}
