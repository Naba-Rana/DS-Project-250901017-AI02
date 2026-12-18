#pragma once
#include <iostream>
#include "Story.h"
#include "DynamicArray.h"
#include "SingleList.h"
#include "DoubleList.h"
#include "StoryBST.h"
#include "StoryQueue.h"

// The five structures use slightly different function names.
// These small helpers give them one common interface, so the benchmark
// and the menu can treat all of them in the same way.

// Does this structure support random access (delete by ID, next/previous)?
// Only the Queue does not.
template <class T> bool supportsRandomAccess(T&) { return true; }
inline bool supportsRandomAccess(StoryQueue&) { return false; }

// Delete a story by ID
template <class T> bool removeStory(T& s, int id) { return s.deleteById(id); }
inline bool removeStory(StoryQueue&, int) { return false; }

// Show stories of one user
template <class T> void showUserStories(T& s, int userId, int maxShow) {
    s.printUserStories(userId, maxShow);
}
inline void showUserStories(StoryQueue&, int, int) {
    std::cout << "  (A queue can only count stories, it cannot list them)\n";
}

// Height of the tree (only the BST has a height)
template <class T> int treeHeight(T&) { return -1; }
inline int treeHeight(StoryBST& t) { return t.height(); }

// Next and previous story of the same user. -1 means "none".
inline void getNeighbors(StoryArray& s, int id, int& nextId, int& prevId) {
    nextId = -1; prevId = -1;
    int i = s.findIndexById(id);
    if (i == -1) return;
    int n = s.nextOfUser(i);
    int p = s.previousOfUser(i);
    if (n != -1) nextId = s.getAt(n).storyId;
    if (p != -1) prevId = s.getAt(p).storyId;
}

inline void getNeighbors(StoryList& s, int id, int& nextId, int& prevId) {
    nextId = -1; prevId = -1;
    Story* n = s.nextOfUser(id);
    Story* p = s.previousOfUser(id);
    if (n != nullptr) nextId = n->storyId;
    if (p != nullptr) prevId = p->storyId;
}

inline void getNeighbors(StoryDList& s, int id, int& nextId, int& prevId) {
    nextId = -1; prevId = -1;
    DNode* node = s.findById(id);
    if (node == nullptr) return;
    DNode* n = s.nextOfUser(node);
    DNode* p = s.previousOfUser(node);
    if (n != nullptr) nextId = n->story.storyId;
    if (p != nullptr) prevId = p->story.storyId;
}

inline void getNeighbors(StoryBST& s, int id, int& nextId, int& prevId) {
    nextId = -1; prevId = -1;
    BNode* node = s.findById(id);
    if (node == nullptr) return;
    BNode* n = s.nextOfUser(node);
    BNode* p = s.previousOfUser(node);
    if (n != nullptr) nextId = n->story.storyId;
    if (p != nullptr) prevId = p->story.storyId;
}

inline void getNeighbors(StoryQueue&, int, int& nextId, int& prevId) {
    nextId = -1; prevId = -1;   // a queue has no next/previous navigation
}