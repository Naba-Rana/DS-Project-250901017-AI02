#pragma once
#include <iostream>
#include "Story.h"

// One link of the chain: a story + pointers to the next AND previous link
struct DNode {
    Story story;
    DNode* next;
    DNode* prev;
};

// Story storage using a Doubly Linked List (written from scratch)
class StoryDList {
private:
    DNode* head;     // first node
    DNode* tail;     // last node
    int count;

    // Remove one node from the chain and free its memory
    void unlink(DNode* node) {
        if (node->prev != nullptr) node->prev->next = node->next;
        else head = node->next;                  // node was the first one
        if (node->next != nullptr) node->next->prev = node->prev;
        else tail = node->prev;                  // node was the last one
        delete node;
        count--;
    }

public:
    long long comparisons;

    StoryDList() {
        head = nullptr;
        tail = nullptr;
        count = 0;
        comparisons = 0;
    }

    ~StoryDList() {
        while (head != nullptr) {
            DNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    StoryDList(const StoryDList&) = delete;
    StoryDList& operator=(const StoryDList&) = delete;

    int getSize() const { return count; }
    long long memoryBytes() const { return (long long)count * sizeof(DNode); }
    void resetComparisons() { comparisons = 0; }

    // 1) Post a new story at the end
    void postStory(const Story& s) {
        DNode* node = new DNode;
        node->story = s;
        node->next = nullptr;
        node->prev = tail;
        if (tail == nullptr) head = node;        // list was empty
        else tail->next = node;
        tail = node;
        count++;
    }

    // Find a story by ID. Returns nullptr if not found.
    DNode* findById(int storyId) {
        DNode* cur = head;
        while (cur != nullptr) {
            comparisons++;
            if (cur->story.storyId == storyId) return cur;
            cur = cur->next;
        }
        return nullptr;
    }

    // 2) Delete a story by ID
    bool deleteById(int storyId) {
        DNode* node = findById(storyId);
        if (node == nullptr) return false;
        unlink(node);
        return true;
    }

    // 3) Add one view to a story
    bool addView(int storyId) {
        DNode* node = findById(storyId);
        if (node == nullptr) return false;
        node->story.views++;
        return true;
    }

    // 4) Count how many stories one user has
    int countUserStories(int userId) {
        int total = 0;
        DNode* cur = head;
        while (cur != nullptr) {
            comparisons++;
            if (cur->story.userId == userId) total++;
            cur = cur->next;
        }
        return total;
    }

    // Show the stories of one user (at most 'maxShow' lines)
    void printUserStories(int userId, int maxShow = 10) {
        int shown = 0;
        DNode* cur = head;
        while (cur != nullptr && shown < maxShow) {
            comparisons++;
            if (cur->story.userId == userId) {
                std::cout << "  Story " << cur->story.storyId
                          << " | time " << cur->story.postTime
                          << " | views " << cur->story.views << "\n";
                shown++;
            }
            cur = cur->next;
        }
    }

    // 5) Next story of the same user, starting from a story we are viewing now
    DNode* nextOfUser(DNode* current) {
        DNode* cur = current->next;
        while (cur != nullptr) {
            comparisons++;
            if (cur->story.userId == current->story.userId) return cur;
            cur = cur->next;
        }
        return nullptr;
    }

    // 6) Previous story of the same user: we simply walk BACKWARDS
    DNode* previousOfUser(DNode* current) {
        DNode* cur = current->prev;
        while (cur != nullptr) {
            comparisons++;
            if (cur->story.userId == current->story.userId) return cur;
            cur = cur->prev;
        }
        return nullptr;
    }

    // 7) Delete all stories older than 24 hours. Returns how many were removed.
    int deleteExpired(int currentTime) {
        int removed = 0;
        DNode* cur = head;
        while (cur != nullptr) {
            DNode* nextNode = cur->next;                 // save before deleting
            comparisons++;
            int age = currentTime - cur->story.postTime;
            if (age >= EXPIRY_MINUTES) {
                unlink(cur);
                removed++;
            }
            cur = nextNode;
        }
        return removed;
    }
};