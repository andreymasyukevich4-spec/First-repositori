#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "TaxiFleet.h"
#include <string>

using namespace std;

class FileManager {
private:
    static void parseCar(TaxiFleet& fleet, const string& line);
    static void parseOrder(TaxiFleet& fleet, const string& line);
    static string getCurrentDateTime();

public:
    static void logAction(const string& action, const string& type = "INFO", const string& filename = "log.txt");
    static void saveToFile(const TaxiFleet& fleet, const string& filename);
    static void loadFromFile(TaxiFleet& fleet, const string& filename);
    static void generateReport(const TaxiFleet& fleet, const string& filename);
};

#endif