#pragma once
#include "Story.h"

// One person standing in the line: a story + pointer to the next one
struct QNode {
    Story story;
    QNode* next;
};

// Story storage using a Queue (First In, First Out), written from scratch.
// Stories are expected to arrive in time order, so the oldest is at the front.
class StoryQueue {
private:
    QNode* front;    // oldest story (leaves first)
    QNode* rear;     // newest story (joins here)
    int count;

public:
    long long comparisons;

    StoryQueue() {
        front = nullptr;
        rear = nullptr;
        count = 0;
        comparisons = 0;
    }

    ~StoryQueue() {
        while (front != nullptr) {
            QNode* temp = front;
            front = front->next;
            delete temp;
        }
    }

    StoryQueue(const StoryQueue&) = delete;
    StoryQueue& operator=(const StoryQueue&) = delete;

    int getSize() const { return count; }
    bool isEmpty() const { return count == 0; }
    long long memoryBytes() const { return (long long)count * sizeof(QNode); }
    void resetComparisons() { comparisons = 0; }

    // 1) Post a story = join the line at the rear (enqueue)
    void postStory(const Story& s) {
        QNode* node = new QNode;
        node->story = s;
        node->next = nullptr;
        if (rear == nullptr) {       // queue was empty
            front = node;
            rear = node;
        } else {
            rear->next = node;
            rear = node;
        }
        count++;
    }

    // Look at the oldest story without removing it
    bool peek(Story& out) const {
        if (front == nullptr) return false;
        out = front->story;
        return true;
    }

    // Remove the oldest story (dequeue)
    bool dequeue(Story& out) {
        if (front == nullptr) return false;
        QNode* temp = front;
        out = temp->story;
        front = front->next;
        if (front == nullptr) rear = nullptr;    // queue became empty
        delete temp;
        count--;
        return true;
    }

    // 2) Delete expired stories. Only the front is checked: as soon as we
    //    meet a fresh story, all the stories behind it are fresh too.
    int deleteExpired(int currentTime) {
        int removed = 0;
        while (front != nullptr) {
            comparisons++;
            int age = currentTime - front->story.postTime;
            if (age < EXPIRY_MINUTES) break;     // fresh story, stop
            QNode* temp = front;
            front = front->next;
            delete temp;
            count--;
            removed++;
        }
        if (front == nullptr) rear = nullptr;
        return removed;
    }

    // 3) Count stories of one user (a queue has to walk through everything)
    int countUserStories(int userId) {
        int total = 0;
        QNode* cur = front;
        while (cur != nullptr) {
            comparisons++;
            if (cur->story.userId == userId) total++;
            cur = cur->next;
        }
        return total;
    }

    // 4) Find a story by ID (also a full walk)
    QNode* findById(int storyId) {
        QNode* cur = front;
        while (cur != nullptr) {
            comparisons++;
            if (cur->story.storyId == storyId) return cur;
            cur = cur->next;
        }
        return nullptr;
    }

    // 5) Add one view
    bool addView(int storyId) {
        QNode* node = findById(storyId);
        if (node == nullptr) return false;
        node->story.views++;
        return true;
    }
};