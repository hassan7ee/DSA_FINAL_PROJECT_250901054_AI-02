#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "record.h"

struct HashNode {
    ConsumptionRecord info;
    HashNode* next;
    HashNode(const ConsumptionRecord& item) : info(item), next(nullptr) {}
};

class HashTable {
public:
    long long comparisons;
    long long collisions;

    HashTable(int buckets = 100003)
        : bucketCount(buckets), count(0), comparisons(0), collisions(0) {
        table = new HashNode*[bucketCount];
        for (int i = 0; i < bucketCount; i++) table[i] = nullptr;
    }

    ~HashTable() {
        destroy();
        delete[] table;
    }

    void resetMetrics() {
        comparisons = 0;
        collisions = 0;
    }

    int length() const { return count; }

    double getMemoryMB() const {
        double bytes = static_cast<double>(bucketCount) * sizeof(HashNode*)
                     + static_cast<double>(count) * sizeof(HashNode);
        return bytes / (1024.0 * 1024.0);
    }

    int hashFunction(int key) const {
        int idx = key % bucketCount;
        return (idx < 0) ? idx + bucketCount : idx;
    }

    void insert(const ConsumptionRecord& item) {
        int idx = hashFunction(item.recordID);
        if (table[idx] != nullptr) collisions++;
        HashNode* newNode = new HashNode(item);
        newNode->next = table[idx];
        table[idx] = newNode;
        count++;
    }

    bool search(int targetID, ConsumptionRecord* out = nullptr) {
        int idx = hashFunction(targetID);
        HashNode* curr = table[idx];
        while (curr != nullptr) {
            comparisons++;
            if (curr->info.recordID == targetID) {
                if (out != nullptr) *out = curr->info;
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    bool update(int targetID, float newHours) {
        int idx = hashFunction(targetID);
        HashNode* curr = table[idx];
        while (curr != nullptr) {
            comparisons++;
            if (curr->info.recordID == targetID) {
                curr->info.hoursUsed = newHours;
                curr->info.calculateUnits();
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    bool remove(int targetID) {
        int idx = hashFunction(targetID);
        HashNode* curr = table[idx];
        HashNode* prev = nullptr;
        while (curr != nullptr) {
            comparisons++;
            if (curr->info.recordID == targetID) {
                if (prev == nullptr) table[idx] = curr->next;
                else prev->next = curr->next;
                delete curr;
                count--;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    double totalUnits() const {
        double sum = 0.0;
        for (int i = 0; i < bucketCount; i++) {
            HashNode* curr = table[i];
            while (curr != nullptr) {
                sum += curr->info.unitsConsumed;
                curr = curr->next;
            }
        }
        return sum;
    }

    void destroy() {
        for (int i = 0; i < bucketCount; i++) {
            HashNode* curr = table[i];
            while (curr != nullptr) {
                HashNode* temp = curr;
                curr = curr->next;
                delete temp;
            }
            table[i] = nullptr;
        }
        count = 0;
    }

private:
    HashNode** table;
    int bucketCount;
    int count;
};

#endif