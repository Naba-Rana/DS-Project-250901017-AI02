#pragma once
#include <iostream>
#include "Story.h"

// One link of the chain: a story + pointer to the next link
struct SNode {
    Story story;
    SNode* next;
};

// Story storage using a Singly Linked List (written from scratch)
class StoryList {
private:
    SNode* head;     // first node
    SNode* tail;     // last node (so posting at the end is fast)
    int count;       // number of stories

public:
    long long comparisons;   // counts checks (for benchmark)

    StoryList() {
        head = nullptr;
        tail = nullptr;
        count = 0;
        comparisons = 0;
    }

    // Free every node when the list is destroyed
    ~StoryList() {
        while (head != nullptr) {
            SNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // Copying is disabled so two lists never share the same nodes
    StoryList(const StoryList&) = delete;
    StoryList& operator=(const StoryList&) = delete;

    int getSize() const { return count; }
    long long memoryBytes() const { return (long long)count * sizeof(SNode); }
    void resetComparisons() { comparisons = 0; }

    // 1) Post a new story at the end of the list
    void postStory(const Story& s) {
        SNode* node = new SNode;
        node->story = s;
        node->next = nullptr;
        if (head == nullptr) {       // list was empty
            head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        count++;
    }

    // Find a story by ID. Returns nullptr if not found.
    SNode* findById(int storyId) {
        SNode* cur = head;
        while (cur != nullptr) {
            comparisons++;
            if (cur->story.storyId == storyId) return cur;
            cur = cur->next;
        }
        return nullptr;
    }

    // 2) Delete a story by ID
    bool deleteById(int storyId) {
        SNode* prev = nullptr;
        SNode* cur = head;
        while (cur != nullptr) {
            comparisons++;
            if (cur->story.storyId == storyId) {
                if (prev == nullptr) head = cur->next;     // deleting the first node
                else prev->next = cur->next;               // skip over this node
                if (cur == tail) tail = prev;              // deleted the last node
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    // 3) Add one view to a story
    bool addView(int storyId) {
        SNode* node = findById(storyId);
        if (node == nullptr) return false;
        node->story.views++;
        return true;
    }

        // 4) Count how many stories one user has
    int countUserStories(int userId) {
        int total = 0;
        SNode* cur = head;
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
        SNode* cur = head;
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

    // 5) Next story of the same user. Returns nullptr if there is none.
    Story* nextOfUser(int storyId) {
        SNode* node = findById(storyId);
        if (node == nullptr) return nullptr;
        SNode* cur = node->next;
        while (cur != nullptr) {
            comparisons++;
            if (cur->story.userId == node->story.userId) return &cur->story;
            cur = cur->next;
        }
        return nullptr;
    }

    // 6) Previous story of the same user. We can only move forward, so we
    //    start from the head and remember the last story of that user.
    Story* previousOfUser(int storyId) {
        SNode* node = findById(storyId);
        if (node == nullptr) return nullptr;
        Story* last = nullptr;
        SNode* cur = head;
        while (cur != node) {
            comparisons++;
            if (cur->story.userId == node->story.userId) last = &cur->story;
            cur = cur->next;
        }
        return last;
    }

    // 7) Delete all stories older than 24 hours. Returns how many were removed.
    int deleteExpired(int currentTime) {
        int removed = 0;
        SNode* prev = nullptr;
        SNode* cur = head;
        while (cur != nullptr) {
            SNode* nextNode = cur->next;                  // save before deleting
            comparisons++;
            int age = currentTime - cur->story.postTime;
            if (age >= EXPIRY_MINUTES) {                  // expired: remove it
                if (prev == nullptr) head = nextNode;
                else prev->next = nextNode;
                if (cur == tail) tail = prev;
                delete cur;
                count--;
                removed++;
            } else {
                prev = cur;                               // fresh: keep it
            }
            cur = nextNode;
        }
        return removed;
    }
};