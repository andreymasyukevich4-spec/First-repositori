#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "TaxiFleet.h"
#include <string>

using namespace std;

class FileManager {
public:
    static void saveToFile(const TaxiFleet& fleet, const string& filename);
    static void loadFromFile(TaxiFleet& fleet, const string& filename);
    static void generateReport(const TaxiFleet& fleet, const string& filename);
    static void logAction(const string& action, const string& filename);
};

#endif