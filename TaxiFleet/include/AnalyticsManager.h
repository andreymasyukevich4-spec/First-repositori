#ifndef ANALYTICSMANAGER_H
#define ANALYTICSMANAGER_H

#include "TaxiFleet.h"
#include <vector>
#include <map>
#include <set>
#include <string>

using namespace std;

class AnalyticsManager {
private:
    static vector<Car*> getVectorCopy(const TaxiFleet& fleet);
public:
    static void sortCarsBySeats(TaxiFleet& fleet);
    static void findCarsByModel(const TaxiFleet& fleet, const string& model);
    static void getMinMaxSeats(const TaxiFleet& fleet);
    static void countCarsWithCondition(const TaxiFleet& fleet, int minSeats);
    static void groupCarsByType(const TaxiFleet& fleet);
    static void getUniqueDrivers(const TaxiFleet& fleet);
    static void printStatistics(const TaxiFleet& fleet);
    static void addCarSTL(TaxiFleet& fleet, Car* car);
    static void removeCarsByModelSTL(TaxiFleet& fleet, const string& model);
};

#endif