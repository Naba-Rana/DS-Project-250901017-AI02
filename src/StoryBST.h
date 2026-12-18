#pragma once
#include <iostream>
#include "Story.h"

// One node of the tree: a story + left and right child
struct BNode {
    Story story;
    BNode* left;
    BNode* right;
};

// A small stack of node pointers (we use it instead of recursion,
// because a skewed tree can be 10,000+ levels deep and recursion would crash)
class NodeStack {
private:
    BNode** items;
    int top;
public:
    NodeStack(int capacity) {
        items = new BNode*[capacity + 1];
        top = 0;
    }
    ~NodeStack() { delete[] items; }
    NodeStack(const NodeStack&) = delete;
    NodeStack& operator=(const NodeStack&) = delete;

    void push(BNode* n) { items[top++] = n; }
    BNode* pop() { return items[--top]; }
    bool isEmpty() const { return top == 0; }
};

// Story storage using a Binary Search Tree (written from scratch).
// Key = (postTime, storyId), so every key is unique.
class StoryBST {
private:
    BNode* root;
    int count;

    // true if key A comes before key B
    static bool isBefore(int timeA, int idA, int timeB, int idB) {
        if (timeA != timeB) return timeA < timeB;
        return idA < idB;
    }

    // Remove the node with this exact key (time, id)
    bool removeKey(int time, int id) {
        BNode* parent = nullptr;
        BNode* cur = root;
        while (cur != nullptr) {
            comparisons++;
            if (cur->story.postTime == time && cur->story.storyId == id) break;
            parent = cur;
            if (isBefore(time, id, cur->story.postTime, cur->story.storyId))
                cur = cur->left;
            else
                cur = cur->right;
        }
        if (cur == nullptr) return false;           // not found

        // Two children: copy the smallest story of the right side into this
        // node, then remove that smallest node instead (it has no left child).
        if (cur->left != nullptr && cur->right != nullptr) {
            BNode* succParent = cur;
            BNode* succ = cur->right;
            while (succ->left != nullptr) {
                succParent = succ;
                succ = succ->left;
            }
            cur->story = succ->story;
            parent = succParent;
            cur = succ;
        }

        // Now 'cur' has at most one child. Connect that child to the parent.
        BNode* child = (cur->left != nullptr) ? cur->left : cur->right;
        if (parent == nullptr) root = child;
        else if (parent->left == cur) parent->left = child;
        else parent->right = child;

        delete cur;
        count--;
        return true;
    }

public:
    long long comparisons;

    StoryBST() {
        root = nullptr;
        count = 0;
        comparisons = 0;
    }

    // Free all nodes (stack based, no recursion)
    ~StoryBST() {
        if (root == nullptr) return;
        NodeStack st(count);
        st.push(root);
        while (!st.isEmpty()) {
            BNode* n = st.pop();
            if (n->left != nullptr) st.push(n->left);
            if (n->right != nullptr) st.push(n->right);
            delete n;
        }
    }

    StoryBST(const StoryBST&) = delete;
    StoryBST& operator=(const StoryBST&) = delete;

    int getSize() const { return count; }
    long long memoryBytes() const { return (long long)count * sizeof(BNode); }
    void resetComparisons() { comparisons = 0; }

    // 1) Post a story: walk down from the root until an empty place is found
    void postStory(const Story& s) {
        BNode* node = new BNode;
        node->story = s;
        node->left = nullptr;
        node->right = nullptr;

        if (root == nullptr) {
            root = node;
            count++;
            return;
        }
        BNode* cur = root;
        while (true) {
            comparisons++;
            if (isBefore(s.postTime, s.storyId, cur->story.postTime, cur->story.storyId)) {
                if (cur->left == nullptr) { cur->left = node; break; }
                cur = cur->left;
            } else {
                if (cur->right == nullptr) { cur->right = node; break; }
                cur = cur->right;
            }
        }
        count++;
    }

    // Find a story by ID. The tree is ordered by time, so we must visit
    // nodes one by one (in-order walk). Returns nullptr if not found.
    BNode* findById(int storyId) {
        NodeStack st(count);
        BNode* cur = root;
        while (cur != nullptr || !st.isEmpty()) {
            while (cur != nullptr) {
                st.push(cur);
                cur = cur->left;
            }
            cur = st.pop();
            comparisons++;
            if (cur->story.storyId == storyId) return cur;
            cur = cur->right;
        }
        return nullptr;
    }

    // 2) Delete a story by ID
    bool deleteById(int storyId) {
        BNode* node = findById(storyId);
        if (node == nullptr) return false;
        return removeKey(node->story.postTime, node->story.storyId);
    }

    // 3) Add one view to a story
    bool addView(int storyId) {
        BNode* node = findById(storyId);
        if (node == nullptr) return false;
        node->story.views++;
        return true;
    }

    // Height of the tree (number of levels), counted level by level
    int height() {
        if (root == nullptr) return 0;
        BNode** queue = new BNode*[count];
        int head = 0, tail = 0, levels = 0;
        queue[tail++] = root;
        while (head < tail) {
            int levelSize = tail - head;
            for (int i = 0; i < levelSize; i++) {
                BNode* n = queue[head++];
                if (n->left != nullptr) queue[tail++] = n->left;
                if (n->right != nullptr) queue[tail++] = n->right;
            }
            levels++;
        }
        delete[] queue;
        return levels;
    }

        // 4) Count how many stories one user has
    int countUserStories(int userId) {
        int total = 0;
        NodeStack st(count);
        BNode* cur = root;
        while (cur != nullptr || !st.isEmpty()) {
            while (cur != nullptr) {
                st.push(cur);
                cur = cur->left;
            }
            cur = st.pop();
            comparisons++;
            if (cur->story.userId == userId) total++;
            cur = cur->right;
        }
        return total;
    }

    // Show the stories of one user in time order (at most 'maxShow' lines)
    void printUserStories(int userId, int maxShow = 10) {
        int shown = 0;
        NodeStack st(count);
        BNode* cur = root;
        while ((cur != nullptr || !st.isEmpty()) && shown < maxShow) {
            while (cur != nullptr) {
                st.push(cur);
                cur = cur->left;
            }
            cur = st.pop();
            comparisons++;
            if (cur->story.userId == userId) {
                std::cout << "  Story " << cur->story.storyId
                          << " | time " << cur->story.postTime
                          << " | views " << cur->story.views << "\n";
                shown++;
            }
            cur = cur->right;
        }
    }

    // The story that comes right AFTER this one in time order
    BNode* successorOf(BNode* node) {
        BNode* result = nullptr;
        BNode* cur = root;
        while (cur != nullptr) {
            comparisons++;
            if (isBefore(node->story.postTime, node->story.storyId,
                         cur->story.postTime, cur->story.storyId)) {
                result = cur;          // cur is bigger, maybe the answer
                cur = cur->left;
            } else {
                cur = cur->right;
            }
        }
        return result;
    }

    // The story that comes right BEFORE this one in time order
    BNode* predecessorOf(BNode* node) {
        BNode* result = nullptr;
        BNode* cur = root;
        while (cur != nullptr) {
            comparisons++;
            if (isBefore(cur->story.postTime, cur->story.storyId,
                         node->story.postTime, node->story.storyId)) {
                result = cur;          // cur is smaller, maybe the answer
                cur = cur->right;
            } else {
                cur = cur->left;
            }
        }
        return result;
    }

    // 5) Next story (newer) of the same user
    BNode* nextOfUser(BNode* node) {
        BNode* cur = successorOf(node);
        while (cur != nullptr && cur->story.userId != node->story.userId) {
            cur = successorOf(cur);
        }
        return cur;
    }

    // 6) Previous story (older) of the same user
    BNode* previousOfUser(BNode* node) {
        BNode* cur = predecessorOf(node);
        while (cur != nullptr && cur->story.userId != node->story.userId) {
            cur = predecessorOf(cur);
        }
        return cur;
    }

    // 7) Delete all stories older than 24 hours. The smallest time is at the
    //    left-most node, so we remove from there until a fresh story appears.
    int deleteExpired(int currentTime) {
        int removed = 0;
        while (root != nullptr) {
            BNode* parent = nullptr;
            BNode* cur = root;
            while (cur->left != nullptr) {         // go to the left-most node
                comparisons++;
                parent = cur;
                cur = cur->left;
            }
            comparisons++;
            int age = currentTime - cur->story.postTime;
            if (age < EXPIRY_MINUTES) break;       // oldest is fresh, so all are fresh

            BNode* child = cur->right;             // left-most has no left child
            if (parent == nullptr) root = child;
            else parent->left = child;
            delete cur;
            count--;
            removed++;
        }
        return removed;
    }
};