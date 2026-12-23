#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <iostream>
#include "record.h"
using namespace std;

struct DLLNode {
    ConsumptionRecord info;
    DLLNode* next;
    DLLNode* back;
};

class DoublyLinkedList {
public:
    long long comparisons;

    DoublyLinkedList() : first(nullptr), last(nullptr), count(0), comparisons(0) {}
    ~DoublyLinkedList() { destroy(); }

    int length() const { return count; }
    bool isEmptyList() const { return first == nullptr; }

    void destroy() {
        while (first != nullptr) {
            DLLNode* temp = first;
            first = first->next;
            delete temp;
        }
        last = nullptr;
        count = 0;
    }

    void resetMetrics() { comparisons = 0; }

    double getMemoryMB() const {
        double bytes = static_cast<double>(count) * sizeof(DLLNode) + sizeof(*this);
        return bytes / (1024.0 * 1024.0);
    }

    void insertBack(const ConsumptionRecord& item) {
        DLLNode* newNode = new DLLNode{item, nullptr, last};
        if (last == nullptr) {
            first = last = newNode;
        } else {
            last->next = newNode;
            last = newNode;
        }
        count++;
    }

    void insert(const ConsumptionRecord& item) {
        DLLNode* newNode = new DLLNode{item, nullptr, nullptr};
        DLLNode* curr = first;
        DLLNode* trail = nullptr;

        while (curr != nullptr && curr->info.recordID < item.recordID) {
            comparisons++;
            trail = curr;
            curr = curr->next;
        }
        comparisons++;

        newNode->next = curr;
        newNode->back = trail;
        if (trail == nullptr) first = newNode;
        else trail->next = newNode;
        if (curr == nullptr) last = newNode;
        else curr->back = newNode;
        count++;
    }

    bool search(int targetID, ConsumptionRecord* out = nullptr) {
        DLLNode* curr = first;
        while (curr != nullptr && curr->info.recordID < targetID) {
            comparisons++;
            curr = curr->next;
        }
        comparisons++;
        if (curr != nullptr && curr->info.recordID == targetID) {
            if (out != nullptr) *out = curr->info;
            return true;
        }
        return false;
    }

    bool update(int targetID, float newHours) {
        DLLNode* curr = first;
        while (curr != nullptr && curr->info.recordID < targetID) {
            comparisons++;
            curr = curr->next;
        }
        comparisons++;
        if (curr != nullptr && curr->info.recordID == targetID) {
            curr->info.hoursUsed = newHours;
            curr->info.calculateUnits();
            return true;
        }
        return false;
    }

    bool remove(int targetID) {
        DLLNode* curr = first;
        while (curr != nullptr && curr->info.recordID < targetID) {
            comparisons++;
            curr = curr->next;
        }
        comparisons++;
        if (curr == nullptr || curr->info.recordID != targetID) return false;

        if (curr->back == nullptr) first = curr->next;
        else curr->back->next = curr->next;

        if (curr->next == nullptr) last = curr->back;
        else curr->next->back = curr->back;

        delete curr;
        count--;
        return true;
    }

    double totalUnits() const {
        double sum = 0.0;
        for (DLLNode* c = first; c != nullptr; c = c->next)
            sum += c->info.unitsConsumed;
        return sum;
    }

    void aggregateByAppliance(double totals[10]) const {
        for (int i = 0; i < 10; i++) totals[i] = 0.0;
        for (DLLNode* c = first; c != nullptr; c = c->next) {
            int idx = c->info.applianceID - 1;
            if (idx >= 0 && idx < 10)
                totals[idx] += c->info.unitsConsumed;
        }
    }

private:
    DLLNode* first;
    DLLNode* last;
    int count;
};

#endif