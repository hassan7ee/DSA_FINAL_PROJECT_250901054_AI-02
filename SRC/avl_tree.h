#ifndef AVL_TREE_H
#define AVL_TREE_H

#include <iostream>
#include "record.h"
using namespace std;

struct AVLNode {
    ConsumptionRecord info;
    AVLNode* llink;
    AVLNode* rlink;
    int height;

    AVLNode(const ConsumptionRecord& item)
        : info(item), llink(nullptr), rlink(nullptr), height(1) {}
};

class AVLTree {
public:
    long long comparisons;
    long long rotations;

    AVLTree() : root(nullptr), count(0), comparisons(0), rotations(0) {}
    ~AVLTree() { destroy(); }

    void resetMetrics() {
        comparisons = 0;
        rotations = 0;
    }

    int length() const { return count; }
    int getHeight() const { return height(root); }

    double getMemoryMB() const {
        double bytes = static_cast<double>(count) * sizeof(AVLNode) + sizeof(*this);
        return bytes / (1024.0 * 1024.0);
    }

    void insert(const ConsumptionRecord& item) { root = insertRec(root, item); }
    bool search(int targetID, ConsumptionRecord* out = nullptr) { return searchRec(root, targetID, out); }

    bool update(int targetID, float newHours) {
        AVLNode* curr = root;
        while (curr != nullptr) {
            comparisons++;
            if (curr->info.recordID == targetID) {
                curr->info.hoursUsed = newHours;
                curr->info.calculateUnits();
                return true;
            }
            curr = (targetID < curr->info.recordID) ? curr->llink : curr->rlink;
        }
        return false;
    }

    bool remove(int targetID) {
        bool deleted = false;
        root = removeRec(root, targetID, deleted);
        if (deleted) count--;
        return deleted;
    }

    double totalUnits() const {
        double sum = 0.0;
        totalUnitsRec(root, sum);
        return sum;
    }

    void destroy() {
        destroyRec(root);
        root = nullptr;
        count = 0;
    }

private:
    AVLNode* root;
    int count;

    int maxVal(int a, int b) const { return (a > b) ? a : b; }
    int height(AVLNode* n) const { return (n == nullptr) ? 0 : n->height; }
    void updateHeight(AVLNode* n) { n->height = 1 + maxVal(height(n->llink), height(n->rlink)); }
    int balanceFactor(AVLNode* n) const { return (n == nullptr) ? 0 : height(n->llink) - height(n->rlink); }

    AVLNode* rotateRight(AVLNode* n) {
        rotations++;
        AVLNode* child = n->llink;
        AVLNode* childRight = child->rlink;
        child->rlink = n;
        n->llink = childRight;
        updateHeight(n);
        updateHeight(child);
        return child;
    }

    AVLNode* rotateLeft(AVLNode* n) {
        rotations++;
        AVLNode* child = n->rlink;
        AVLNode* childLeft = child->llink;
        child->llink = n;
        n->rlink = childLeft;
        updateHeight(n);
        updateHeight(child);
        return child;
    }

    AVLNode* rebalance(AVLNode* n) {
        updateHeight(n);
        int bf = balanceFactor(n);
        if (bf > 1) {
            if (balanceFactor(n->llink) < 0) n->llink = rotateLeft(n->llink);
            return rotateRight(n);
        }
        if (bf < -1) {
            if (balanceFactor(n->rlink) > 0) n->rlink = rotateRight(n->rlink);
            return rotateLeft(n);
        }
        return n;
    }

    AVLNode* insertRec(AVLNode* n, const ConsumptionRecord& item) {
        if (n == nullptr) {
            count++;
            return new AVLNode(item);
        }
        comparisons++;
        if (item.recordID < n->info.recordID) n->llink = insertRec(n->llink, item);
        else if (item.recordID > n->info.recordID) n->rlink = insertRec(n->rlink, item);
        else return n;
        return rebalance(n);
    }

    AVLNode* findMin(AVLNode* n) {
        while (n->llink != nullptr) n = n->llink;
        return n;
    }

    AVLNode* removeRec(AVLNode* n, int targetID, bool& deleted) {
        if (n == nullptr) return nullptr;
        comparisons++;
        if (targetID < n->info.recordID) n->llink = removeRec(n->llink, targetID, deleted);
        else if (targetID > n->info.recordID) n->rlink = removeRec(n->rlink, targetID, deleted);
        else {
            deleted = true;
            if (n->llink == nullptr || n->rlink == nullptr) {
                AVLNode* temp = (n->llink != nullptr) ? n->llink : n->rlink;
                delete n;
                return temp;
            }
            AVLNode* succ = findMin(n->rlink);
            n->info = succ->info;
            bool dummy = false;
            n->rlink = removeRec(n->rlink, succ->info.recordID, dummy);
        }
        return rebalance(n);
    }

    bool searchRec(AVLNode* n, int targetID, ConsumptionRecord* out) {
        if (n == nullptr) return false;
        comparisons++;
        if (n->info.recordID == targetID) {
            if (out != nullptr) *out = n->info;
            return true;
        }
        return (targetID < n->info.recordID)
            ? searchRec(n->llink, targetID, out)
            : searchRec(n->rlink, targetID, out);
    }

    void totalUnitsRec(AVLNode* n, double& sum) const {
        if (n != nullptr) {
            totalUnitsRec(n->llink, sum);
            sum += n->info.unitsConsumed;
            totalUnitsRec(n->rlink, sum);
        }
    }

    void destroyRec(AVLNode* n) {
        if (n != nullptr) {
            destroyRec(n->llink);
            destroyRec(n->rlink);
            delete n;
        }
    }
};

#endif