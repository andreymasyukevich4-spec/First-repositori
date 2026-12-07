#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "TaxiFleet.h"
#include <string>
#include <fstream>

using namespace std;

class FileManager {
private:
    static void saveCar(ofstream& file, Car* car);
    static void saveOrder(ofstream& file, const Order& order);
    static void parseCar(TaxiFleet& fleet, const string& line);
    static void parseOrder(TaxiFleet& fleet, const string& line);
    static string getCurrentDateTime();
    
    static void writeReportHeader(ofstream& file, const TaxiFleet& fleet);
    static void writeReportCars(ofstream& file, const TaxiFleet& fleet);
    static void writeReportOrders(ofstream& file, const TaxiFleet& fleet);

public:
    static void saveToFile(const TaxiFleet& fleet, const string& filename);
    static void loadFromFile(TaxiFleet& fleet, const string& filename);
    static void generateReport(const TaxiFleet& fleet, const string& filename);
    static void logAction(const string& action, const string& type = "INFO", const string& filename = "log.txt");
};

#endif