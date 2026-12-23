#ifndef RECORD_H
#define RECORD_H

#include <iostream>
#include <iomanip>

struct ConsumptionRecord {
    int recordID;
    int householdID;
    int applianceID;
    int date;
    float powerWatts;
    float hoursUsed;
    float unitsConsumed;

    ConsumptionRecord()
        : recordID(0), householdID(0), applianceID(0),
          date(0), powerWatts(0.0f), hoursUsed(0.0f), unitsConsumed(0.0f) {}

    ConsumptionRecord(int id, int hID, int aID, int d, float watts, float hours)
        : recordID(id), householdID(hID), applianceID(aID),
          date(d), powerWatts(watts), hoursUsed(hours) {
        calculateUnits();
    }

    void calculateUnits() {
        unitsConsumed = (powerWatts * hoursUsed) / 1000.0f;
    }

    void print() const {
        std::cout << "ID: " << recordID
                  << " | House: " << householdID
                  << " | Appliance: " << applianceID
                  << " | Date: " << date
                  << " | Power: " << powerWatts << "W"
                  << " | Hours: " << std::fixed << std::setprecision(2) << hoursUsed
                  << " | Units: " << unitsConsumed << " kWh\n";
    }
};

#endif