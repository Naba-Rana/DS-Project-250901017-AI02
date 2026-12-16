#pragma once
#include <iostream>
#include "Story.h"

// Story storage using a Dynamic Array (written from scratch, no vector)
class StoryArray {
private:
    Story* data;     // the array in memory
    int size;        // how many stories are stored now
    int capacity;    // how many stories the array can hold

    // Make the array twice as big and copy old stories into it
    void grow() {
        int newCapacity = capacity * 2;
        Story* newData = new Story[newCapacity];
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    long long comparisons;   // counts how many checks we did (for benchmark)

    StoryArray() {
        capacity = 10;
        size = 0;
        data = new Story[capacity];
        comparisons = 0;
    }

    ~StoryArray() {
        delete[] data;       // free memory when the object is destroyed
    }

    // Copying is disabled so two objects never share the same memory
    StoryArray(const StoryArray&) = delete;
    StoryArray& operator=(const StoryArray&) = delete;

    int getSize() const { return size; }
    int getCapacity() const { return capacity; }
    long long memoryBytes() const { return (long long)capacity * sizeof(Story); }
    void resetComparisons() { comparisons = 0; }

    // Returns the story at a position (position must be valid)
    const Story& getAt(int index) const { return data[index]; }

    // 1) Post a new story at the end
    void postStory(const Story& s) {
        if (size == capacity) {
            grow();
        }
        data[size] = s;
        size++;
    }

    // Find position of a story by its ID. Returns -1 if not found.
    int findIndexById(int storyId) {
        for (int i = 0; i < size; i++) {
            comparisons++;
            if (data[i].storyId == storyId) {
                return i;
            }
        }
        return -1;
    }

    // 2) Delete a story by ID. Stories after it move one step left.
    bool deleteById(int storyId) {
        int index = findIndexById(storyId);
        if (index == -1) return false;           // not found
        for (int i = index; i < size - 1; i++) {
            data[i] = data[i + 1];               // shifting
        }
        size--;
        return true;
    }

    // 3) Add one view to a story
    bool addView(int storyId) {
        int index = findIndexById(storyId);
        if (index == -1) return false;
        data[index].views++;
        return true;
    }

        // 4) Count how many stories one user has
    int countUserStories(int userId) {
        int count = 0;
        for (int i = 0; i < size; i++) {
            comparisons++;
            if (data[i].userId == userId) {
                count++;
            }
        }
        return count;
    }

    // Show the stories of one user (shows at most 'maxShow' lines)
    void printUserStories(int userId, int maxShow = 10) {
        int shown = 0;
        for (int i = 0; i < size && shown < maxShow; i++) {
            comparisons++;
            if (data[i].userId == userId) {
                std::cout << "  Story " << data[i].storyId
                          << " | time " << data[i].postTime
                          << " | views " << data[i].views << "\n";
                shown++;
            }
        }
    }

    // 5) Next story of the same user, after position 'fromIndex'. -1 if none.
    int nextOfUser(int fromIndex) {
        int user = data[fromIndex].userId;
        for (int i = fromIndex + 1; i < size; i++) {
            comparisons++;
            if (data[i].userId == user) return i;
        }
        return -1;
    }

    // 6) Previous story of the same user, before position 'fromIndex'. -1 if none.
    int previousOfUser(int fromIndex) {
        int user = data[fromIndex].userId;
        for (int i = fromIndex - 1; i >= 0; i--) {
            comparisons++;
            if (data[i].userId == user) return i;
        }
        return -1;
    }

    // 7) Delete all stories older than 24 hours. Returns how many were removed.
    int deleteExpired(int currentTime) {
        int keep = 0;                                  // where the next kept story goes
        for (int i = 0; i < size; i++) {
            comparisons++;
            int age = currentTime - data[i].postTime;
            if (age < EXPIRY_MINUTES) {                // still fresh, keep it
                data[keep] = data[i];
                keep++;
            }
        }
        int removed = size - keep;
        size = keep;
        return removed;
    }
};