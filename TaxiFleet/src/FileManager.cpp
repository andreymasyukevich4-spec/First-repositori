#include "../include/FileManager.h"
#include "../include/Sedan.h"
#include "../include/Minivan.h"
#include "../include/Exceptions/InvalidDataException.h"
#include "../include/Exceptions/DuplicateException.h"
#include "../include/ElectricCar.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <ctime>

using namespace std;

string FileManager::getCurrentDateTime() {
    time_t now = time(nullptr);
    tm timeInfo{};
    #ifdef _WIN32
        localtime_s(&timeInfo, &now);
    #else
        localtime_r(&now, &timeInfo);
    #endif
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeInfo);
    return string(buffer);
}

void FileManager::logAction(const string& action, const string& type, const string& filename) {
    ofstream file(filename, ios::app);
    if (file.is_open()) {
        file << "[" << getCurrentDateTime() << "] [" << type << "] " << action << "\n";
        file.close();
    }
}

void FileManager::saveToFile(const TaxiFleet& fleet, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Could not open file for writing!");
    }

    file << "[CARS]\n";
    file << fleet.getCars().size() << "\n";
    for (int i = 0; i < fleet.getCars().size(); ++i) {
        Car* car = fleet.getCars().get(i);
        file << car->getType() << ";"
             << car->getRegNumber() << ";"
             << car->getModel() << ";"
             << car->getYear() << ";"
             << car->getSeats() << ";"
             << car->getDriverName();

        if (car->getType() == "Sedan") {
            Sedan* s = dynamic_cast<Sedan*>(car);
            file << ";" << s->getFuelConsumption() << ";" << s->getHasSkiHatch();
        } else if (car->getType() == "Minivan") {
            Minivan* m = dynamic_cast<Minivan*>(car);
            file << ";" << m->getFuelConsumption() << ";" << m->getHasThirdRow();
        } else if (car->getType() == "Electric") {
            ElectricCar* e = dynamic_cast<ElectricCar*>(car);
            file << ";" << e->getBatteryCapacity() << ";" << e->getChargeLevel();
        }
        file << "\n";
    }

    file << "[ORDERS]\n";
    file << fleet.getOrders().size() << "\n";
    for (int i = 0; i < fleet.getOrders().size(); ++i) {
        Order o = fleet.getOrders().get(i);
        file << o.getFromAddress() << ";"
             << o.getToAddress() << ";"
             << o.getPassengers() << "\n";
    }

    file.close();
    logAction("Saved state to " + filename);
}

void FileManager::parseCar(TaxiFleet& fleet, const string& line) {
    stringstream ss(line);
    string type, r, m, d;
    int y, s;
    
    getline(ss, type, ';');
    getline(ss, r, ';');
    getline(ss, m, ';');
    ss >> y; ss.ignore();
    ss >> s; ss.ignore();
    getline(ss, d, ';');

    try {
        if (type == "Sedan") {
            double fuel; int ski;
            ss >> fuel; ss.ignore();
            ss >> ski;
            fleet.addSedan(r, m, y, s, d, fuel, ski == 1);
        } else if (type == "Minivan") {
            double fuel; int third;
            ss >> fuel; ss.ignore();
            ss >> third;
            fleet.addMinivan(r, m, y, s, d, fuel, third == 1);
        } else if (type == "Electric") {
            double bat; int charge;
            ss >> bat; ss.ignore();
            ss >> charge;
            fleet.addElectricCar(r, m, y, s, d, bat, charge);
        }
    } catch (const DuplicateException& e) {
        logAction("Duplicate car skipped: " + r, "ERROR");
    } catch (const InvalidDataException& e) {
        logAction("Invalid car data skipped: " + r, "ERROR");
    } catch (const exception& e) {
        logAction("Unknown error while parsing car: " + line, "ERROR");
    }
}

void FileManager::parseOrder(TaxiFleet& fleet, const string& line) {
    stringstream ss(line);
    string from, to;
    int p;
    getline(ss, from, ';');
    getline(ss, to, ';');
    ss >> p;
    try {
    fleet.addOrder(Order(from, to, p));
    } catch (const exception& e) {
        logAction("Error parsing order: " + line, "ERROR");
    }
}


void FileManager::loadFromFile(TaxiFleet& fleet, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        logAction("Failed to open file for reading: " + filename, "ERROR");
        throw runtime_error("Could not open file for reading!");
    }

    fleet.getCars().clear();
    fleet.getOrders().clear();

    string line;
    enum State { NONE, CARS, ORDERS } state = NONE;
    int count = 0, expected = 0;

    while (getline(file, line)) {
        if (line.empty()) continue;
        
        if (line == "[CARS]") {
            state = CARS;
            expected = 0;
            continue;
        } else if (line == "[ORDERS]") {
            state = ORDERS;
            expected = 0;
            continue;
        }

        if (expected == 0) {
            expected = stoi(line);
            continue;
        }

        if (state == CARS) {
            parseCar(fleet, line);
        } else if (state == ORDERS) {
            parseOrder(fleet, line);
        }
        count++;
        if (count >= expected) {
            expected = 0;
            count = 0;
        }
    }
    file.close();
    logAction("Loaded state from " + filename, "INFO");
}

void FileManager::generateReport(const TaxiFleet& fleet, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Could not open file for report!");
    }

    file << "=== TAXI FLEET REPORT ===\n";
    file << "Generated at: " << getCurrentDateTime() << "\n\n";
    file << "Total cars: " << fleet.getCars().size() << "\n";
    file << "Total orders: " << fleet.getOrders().size() << "\n\n";

    file << "--- Cars ---\n";
    for (int i = 0; i < fleet.getCars().size(); ++i) {
        Car* c = fleet.getCars().get(i);
        file << c->getType() << ": " << c->getModel() << " (" << c->getRegNumber() << ")\n";
    }

    file.close();
    logAction("Generated report " + filename);
}