#include <iostream>
#include <chrono>
#include <string>
#include "DataLoader.h"
#include "StoryBST.h"

using namespace std;
using namespace std::chrono;

double ms(steady_clock::time_point a, steady_clock::time_point b) {
    return duration<double, milli>(b - a).count();
}

void runTest(const string& file, const string& label) {
    cout << "\n===== BST: " << label << " =====\n";
    auto stories = loadStories(file, 100000);
    if (stories.empty()) {
        cout << "Dataset not found. Run data_scripts/generate_stories.py first.\n";
        return;
    }

    StoryBST tree;
    auto t1 = steady_clock::now();
    for (const Story& s : stories) tree.postStory(s);
    auto t2 = steady_clock::now();
    cout << "Posted " << tree.getSize() << " stories in " << ms(t1, t2) << " ms\n";
    cout << "Insert comparisons: " << tree.comparisons << "\n";
    cout << "Tree height: " << tree.height() << "\n";
    cout << "Memory: " << tree.memoryBytes() / (1024.0 * 1024.0) << " MB\n";

    // Find by ID and add a view
    int targetId = stories[99999].storyId;
    tree.resetComparisons();
    BNode* found = tree.findById(targetId);
    cout << "Find story " << targetId << ": " << (found ? "found" : "not found")
         << ", comparisons " << tree.comparisons << "\n";
    int before = found->story.views;
    tree.addView(targetId);
    cout << "Views: " << before << " -> " << found->story.views << "\n";

    // User search and next/previous navigation
    int userId = stories[0].userId;
    cout << "User " << userId << " has " << tree.countUserStories(userId) << " stories\n";
    tree.printUserStories(userId, 3);

    BNode* first = tree.findById(stories[0].storyId);
    tree.resetComparisons();
    BNode* nx = tree.nextOfUser(first);
    if (nx != nullptr) {
        cout << "Next of story " << first->story.storyId << " is " << nx->story.storyId
             << " (comparisons " << tree.comparisons << ")\n";
        BNode* pv = tree.previousOfUser(nx);
        cout << "Previous of story " << nx->story.storyId << " is "
             << (pv ? pv->story.storyId : -1) << "\n";
    }

    // Delete by ID
    int sizeBefore = tree.getSize();
    tree.deleteById(targetId);
    cout << "Delete: size " << sizeBefore << " -> " << tree.getSize() << "\n";

    // Expiry
    tree.resetComparisons();
    t1 = steady_clock::now();
    int removed = tree.deleteExpired(4320);
    t2 = steady_clock::now();
    cout << "Expired " << removed << " stories in " << ms(t1, t2) << " ms, "
         << tree.getSize() << " left, comparisons " << tree.comparisons << "\n";
}

int main() {
    runTest("data/stories_random_100000.csv", "random order");
    runTest("data/stories_sorted_100000.csv", "sorted order (stories arrive in time order)");
    return 0;
}