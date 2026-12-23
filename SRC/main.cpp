#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <chrono>
#include <cstdlib>
#include <iomanip>

#include "record.h"
#include "doubly_linked_list.h"
#include "avl_tree.h"
#include "hash_table.h"

using namespace std;
using namespace std::chrono;

const char* APPLIANCE_NAMES[10] = {
    "Air Conditioner", "Refrigerator", "Ceiling Fan", "LED Lights",
    "Washing Machine", "Microwave Oven", "Water Pump", "Television",
    "Iron", "Electric Heater"
};

struct Operation {
    int type; // 0 = Search, 1 = Update, 2 = Delete, 3 = Insert
    int key;
    float newHours;
};

bool loadCSV(const string& filename, vector<ConsumptionRecord>& records) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open " << filename << "\n";
        return false;
    }
    string line;
    getline(file, line);
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string tok;
        ConsumptionRecord r;
        getline(ss, tok, ','); r.recordID = stoi(tok);
        getline(ss, tok, ','); r.householdID = stoi(tok);
        getline(ss, tok, ','); r.applianceID = stoi(tok);
        getline(ss, tok, ','); r.date = stoi(tok);
        getline(ss, tok, ','); r.powerWatts = stof(tok);
        getline(ss, tok, ','); r.hoursUsed = stof(tok);
        getline(ss, tok, ','); r.unitsConsumed = stof(tok);
        records.push_back(r);
    }
    file.close();
    return true;
}

void addAndAnalyzeRecord(DoublyLinkedList& dll, AVLTree& avl, HashTable& ht) {
    int id, hID, aID, date;
    float watts, hours, rate;

    cout << "\n--- Enter New Electricity Record ---\n";
    cout << "Record ID (e.g., 100001): "; cin >> id;
    cout << "Household ID (1-1000):    "; cin >> hID;
    cout << "Appliance ID (1-10):      "; cin >> aID;
    cout << "Date (YYYYMMDD):          "; cin >> date;
    cout << "Power (Watts):            "; cin >> watts;
    cout << "Hours Used:               "; cin >> hours;
    cout << "Rate (PKR per kWh):       "; cin >> rate;

    ConsumptionRecord r(id, hID, aID, date, watts, hours);
    dll.insertBack(r);
    avl.insert(r);
    ht.insert(r);

    double total = dll.totalUnits();
    double avg = (dll.length() > 0) ? (total / dll.length()) : 0.0;
    double estCost = r.unitsConsumed * rate;

    cout << "\nStored successfully! (Total records in DLL: " << dll.length() << ")\n";
    cout << "Appliance:        " << ((aID >= 1 && aID <= 10) ? APPLIANCE_NAMES[aID - 1] : "Unknown") << "\n";
    cout << "Units Consumed:   " << fixed << setprecision(2) << r.unitsConsumed << " kWh\n";
    cout << "Estimated Cost:   PKR " << estCost << "\n";
    cout << "Dataset Average:  " << avg << " kWh/record\n";

    if (r.unitsConsumed > avg) {
        double saved = r.unitsConsumed * 0.20;
        cout << "Status:           HIGH CONSUMPTION (above average!)\n";
        cout << "Saving Tip:       Cutting usage by 20% saves ~" << saved
             << " kWh (PKR " << (saved * rate) << ").\n";
    } else {
        cout << "Status:           Normal consumption (at or below average).\n";
    }
}

void showFullAnalysis(const DoublyLinkedList& dll) {
    double totals[10];
    dll.aggregateByAppliance(totals);
    double grandTotal = dll.totalUnits();
    double avg = (dll.length() > 0) ? (grandTotal / dll.length()) : 0.0;

    int topIdx = 0;
    for (int i = 1; i < 10; i++) {
        if (totals[i] > totals[topIdx]) topIdx = i;
    }

    float rate;
    cout << "Enter electricity rate (PKR per kWh, e.g., 45): ";
    cin >> rate;

    cout << "\n--- WattWise Full Analysis (from DLL) ---\n";
    for (int i = 0; i < 10; i++) {
        cout << setw(16) << left << APPLIANCE_NAMES[i]
             << ": " << fixed << setprecision(2) << totals[i] << " kWh\n";
    }
    cout << "Total Records:     " << dll.length() << "\n";
    cout << "Total Consumption: " << grandTotal << " kWh\n";
    cout << "Average/Record:    " << avg << " kWh\n";
    cout << "Estimated Bill:    PKR " << (grandTotal * rate) << "\n";
    cout << "Top Consumer:      " << APPLIANCE_NAMES[topIdx]
         << " (" << totals[topIdx] << " kWh)\n";
    double saved = totals[topIdx] * 0.15;
    cout << "Saving Tip:        Reduce " << APPLIANCE_NAMES[topIdx]
         << " usage by 15% to save ~" << saved
         << " kWh (PKR " << (saved * rate) << ").\n";
}

void runBenchmarks(const vector<ConsumptionRecord>& allRecords) {
    ofstream csv("Benchmarks/benchmark_results.csv");
    csv << "DatasetSize,Structure,WorkloadTimeMs,MemoryMB,Comparisons,Rotations,Collisions\n";

    int sizes[] = {10000, 25000, 50000, 100000};
    const int numOps = 10000;

    cout << "\nRunning 10,000-op benchmark across 10k, 25k, 50k, 100k...\n";

    for (int N : sizes) {
        if (N > static_cast<int>(allRecords.size())) continue;

        srand(42);
        vector<Operation> ops;
        ops.reserve(numOps);
        for (int i = 0; i < numOps; i++) {
            int r = rand() % 10;
            int type = (r < 6) ? 0 : (r < 8) ? 1 : (r < 9) ? 2 : 3;
            int key = (type == 3) ? (N + i + 1) : ((rand() % N) + 1);
            float hrs = 1.0f + static_cast<float>(rand() % 10);
            ops.push_back({type, key, hrs});
        }

        // Doubly Linked List
        DoublyLinkedList dll;
        for (int i = 0; i < N; i++) dll.insertBack(allRecords[i]);
        dll.resetMetrics();
        auto t0 = high_resolution_clock::now();
        for (const auto& op : ops) {
            if (op.type == 0) dll.search(op.key);
            else if (op.type == 1) dll.update(op.key, op.newHours);
            else if (op.type == 2) dll.remove(op.key);
            else dll.insertBack(ConsumptionRecord(op.key, 1, 1, 20261101, 1000.0f, op.newHours));
        }
        auto t1 = high_resolution_clock::now();
        double dllMs = duration<double, milli>(t1 - t0).count();
        csv << N << ",DoublyLinkedList," << fixed << setprecision(3)
            << dllMs << "," << dll.getMemoryMB() << "," << dll.comparisons << ",0,0\n";

        // AVL Tree
        AVLTree avl;
        for (int i = 0; i < N; i++) avl.insert(allRecords[i]);
        long long rotLoad = avl.rotations;
        avl.resetMetrics();
        t0 = high_resolution_clock::now();
        for (const auto& op : ops) {
            if (op.type == 0) avl.search(op.key);
            else if (op.type == 1) avl.update(op.key, op.newHours);
            else if (op.type == 2) avl.remove(op.key);
            else avl.insert(ConsumptionRecord(op.key, 1, 1, 20261101, 1000.0f, op.newHours));
        }
        t1 = high_resolution_clock::now();
        double avlMs = duration<double, milli>(t1 - t0).count();
        csv << N << ",AVLTree," << fixed << setprecision(3)
            << avlMs << "," << avl.getMemoryMB() << "," << avl.comparisons
            << "," << (rotLoad + avl.rotations) << ",0\n";

        // Custom Hash Table
        HashTable ht(100003);
        for (int i = 0; i < N; i++) ht.insert(allRecords[i]);
        long long colLoad = ht.collisions;
        ht.resetMetrics();
        t0 = high_resolution_clock::now();
        for (const auto& op : ops) {
            if (op.type == 0) ht.search(op.key);
            else if (op.type == 1) ht.update(op.key, op.newHours);
            else if (op.type == 2) ht.remove(op.key);
            else ht.insert(ConsumptionRecord(op.key, 1, 1, 20261101, 1000.0f, op.newHours));
        }
        t1 = high_resolution_clock::now();
        double htMs = duration<double, milli>(t1 - t0).count();
        csv << N << ",HashTable," << fixed << setprecision(3)
            << htMs << "," << ht.getMemoryMB() << "," << ht.comparisons
            << ",0," << (colLoad + ht.collisions) << "\n";

        cout << "N = " << N << " | DLL: " << fixed << setprecision(2) << dllMs
             << " ms | AVL: " << avlMs << " ms | Hash: " << htMs << " ms\n";
    }

    csv.close();
    cout << "Saved to Benchmarks/benchmark_results.csv\n";
}

int main() {
    vector<ConsumptionRecord> allRecords;
    cout << "Loading Data/dataset_100k.csv...\n";
    if (!loadCSV("Data/dataset_100k.csv", allRecords)) return 1;
    cout << "Loaded " << allRecords.size() << " records.\n";

    DoublyLinkedList dll;
    AVLTree avl;
    HashTable ht(100003);

    for (const auto& r : allRecords) {
        dll.insertBack(r);
        avl.insert(r);
        ht.insert(r);
    }

    int choice = 0;
    while (choice != 5) {
        cout << "\n=== WattWise CLI ===\n"
             << "1. Enter New Record & Analyze (stored in DLL)\n"
             << "2. Full Consumption Analysis & Estimated Bill\n"
             << "3. Run Benchmark Comparison (10k, 25k, 50k, 100k -> CSV)\n"
             << "4. Search Record by ID\n"
             << "5. Exit\n"
             << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            addAndAnalyzeRecord(dll, avl, ht);
        } else if (choice == 2) {
            showFullAnalysis(dll);
        } else if (choice == 3) {
            runBenchmarks(allRecords);
        } else if (choice == 4) {
            int id;
            cout << "Enter recordID: ";
            cin >> id;
            ConsumptionRecord out;
            if (dll.search(id, &out) && avl.search(id) && ht.search(id)) {
                cout << "Found in all 3 structures!\n";
                out.print();
            } else {
                cout << "Record not found.\n";
            }
        }
    }
    return 0;
}