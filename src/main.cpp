#include <chrono>
#include <iostream>
#include <string>
#include <vector>
#include "DataLoader.h"
#include "Benchmark.h"

using namespace std;

// Read a whole number from the keyboard (asks again if the input is not a number)
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) return value;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Please enter a number.\n";
    }
}

// Interactive menu for ONE data structure (works for all five structures)
template <class T>
void interactiveSession(T& s, const string& name, const vector<Story>& data) {
    for (const Story& st : data) s.postStory(st);
    int nextNewId = 1000001;
    cout << "\n" << name << " loaded with " << s.getSize() << " stories.\n";

    int choice = -1;
    while (choice != 0) {
        cout << "\n--- " << name << " ---\n"
             << "1. Post a story\n"
             << "2. View next / previous story of a user\n"
             << "3. Delete expired stories (older than 24h)\n"
             << "4. Show stories of a user\n"
             << "5. Delete story by ID\n"
             << "6. Add a view\n"
             << "7. Show size, memory and comparisons\n"
             << "0. Back to main menu\n";
        choice = readInt("Choice: ");

        if (choice == 1) {
            int userId = readInt("User ID: ");
            Story ns = { nextNewId, userId, NOW_MINUTES, 0, 'A' };
            s.postStory(ns);
            cout << "Posted story " << nextNewId << " for user " << userId << "\n";
            nextNewId++;
        } else if (choice == 2) {
            if (!supportsRandomAccess(s)) {
                cout << "A queue does not support next/previous navigation.\n";
                continue;
            }
            int id = readInt("Story ID: ");
            int nx, pv;
            getNeighbors(s, id, nx, pv);
            if (nx == -1) cout << "Next story of this user: none\n";
            else cout << "Next story of this user: " << nx << "\n";
            if (pv == -1) cout << "Previous story of this user: none\n";
            else cout << "Previous story of this user: " << pv << "\n";
        } else if (choice == 3) {
            s.resetComparisons();
            auto t1 = chrono::steady_clock::now();
            int removed = s.deleteExpired(NOW_MINUTES);
            auto t2 = chrono::steady_clock::now();
            cout << "Removed " << removed << " expired stories in "
                 << elapsedMs(t1, t2) << " ms (comparisons: " << s.comparisons
                 << "). Stories left: " << s.getSize() << "\n";
        } else if (choice == 4) {
            int userId = readInt("User ID: ");
            cout << "User " << userId << " has " << s.countUserStories(userId) << " stories\n";
            showUserStories(s, userId, 10);
        } else if (choice == 5) {
            if (!supportsRandomAccess(s)) {
                cout << "A queue cannot delete a story from the middle.\n";
                continue;
            }
            int id = readInt("Story ID: ");
            if (removeStory(s, id)) cout << "Story " << id << " deleted.\n";
            else cout << "Story " << id << " not found.\n";
        } else if (choice == 6) {
            int id = readInt("Story ID: ");
            if (s.addView(id)) cout << "View added to story " << id << ".\n";
            else cout << "Story " << id << " not found.\n";
        } else if (choice == 7) {
            cout << "Stories stored: " << s.getSize() << "\n"
                 << "Memory used: " << s.memoryBytes() / (1024.0 * 1024.0) << " MB\n"
                 << "Comparisons since last reset: " << s.comparisons << "\n";
            int h = treeHeight(s);
            if (h >= 0) cout << "Tree height: " << h << "\n";
            s.resetComparisons();
        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }
    }
}

int main() {
    vector<Story> loaded;
    bool loadedSorted = false;
    int choice = -1;

    while (choice != 0) {
        cout << "\n===== StoryLoop =====\n"
             << "1. Load dataset (current: " << loaded.size() << " stories)\n"
             << "2. Choose data structure and run live queries\n"
             << "3. Run full benchmark (10k, 25k, 50k, 100k) - takes a few minutes\n"
             << "4. Run quick benchmark (10k only)\n"
             << "0. Exit\n";
        choice = readInt("Choice: ");

        if (choice == 1) {
            int n = readInt("How many records (1 to 100000)? ");
            if (n < 1 || n > 100000) { cout << "Invalid number.\n"; continue; }
            int order = readInt("1 = random order, 2 = sorted by time: ");
            loaded = loadStories("data/stories_random_100000.csv", n);
            if (loaded.empty()) {
                cout << "Dataset not found. Run data_scripts/generate_stories.py first.\n";
                continue;
            }
            loadedSorted = (order == 2);
            if (loadedSorted) sortByTime(loaded);
            cout << "Loaded " << loaded.size() << " stories ("
                 << (loadedSorted ? "sorted by time" : "random order") << ").\n";
        } else if (choice == 2) {
            if (loaded.empty()) { cout << "Please load a dataset first (option 1).\n"; continue; }
            cout << "1. Dynamic Array\n2. Singly Linked List\n3. Doubly Linked List\n"
                 << "4. Queue\n5. Binary Search Tree\n";
            int pick = readInt("Choose structure: ");
            if (pick == 1)      { StoryArray s;  interactiveSession(s, "Dynamic Array", loaded); }
            else if (pick == 2) { StoryList s;   interactiveSession(s, "Singly Linked List", loaded); }
            else if (pick == 3) { StoryDList s;  interactiveSession(s, "Doubly Linked List", loaded); }
            else if (pick == 4) {
                if (!loadedSorted)
                    cout << "Note: a queue expires correctly only when stories arrive in time order (use sorted order).\n";
                StoryQueue s;
                interactiveSession(s, "Queue", loaded);
            }
            else if (pick == 5) { StoryBST s;    interactiveSession(s, "Binary Search Tree", loaded); }
            else cout << "Invalid choice.\n";
        } else if (choice == 3 || choice == 4) {
            vector<Story> all = loadStories("data/stories_random_100000.csv", 100000);
            if (all.empty()) {
                cout << "Dataset not found. Run data_scripts/generate_stories.py first.\n";
                continue;
            }
            vector<int> sizes;
            if (choice == 3) { sizes.push_back(10000); sizes.push_back(25000);
                               sizes.push_back(50000); sizes.push_back(100000); }
            else             { sizes.push_back(10000); }
            runBenchmark(all, sizes, "benchmarks/results.csv");
        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }
    }
    cout << "Goodbye!\n";
    return 0;
}