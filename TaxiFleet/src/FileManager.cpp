#include "../include/FileManager.h"
#include "../include/Sedan.h"
#include "../include/Minivan.h"
#include "../include/ElectricCar.h"
#include "../include/Exceptions/DuplicateException.h"
#include "../include/Exceptions/InvalidDataException.h"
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


void FileManager::saveCar(ofstream& file, Car* car) {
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

void FileManager::saveOrder(ofstream& file, const Order& order) {
    file << order.getFromAddress() << ";"
         << order.getToAddress() << ";"
         << order.getPassengers() << "\n";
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
            
            string extra;
            if (getline(ss, extra, ';')) throw InvalidDataException("Too many fields");

            fleet.addSedan(r, m, y, s, d, fuel, ski == 1);
        } else if (type == "Minivan") {
            double fuel; int third;
            ss >> fuel; ss.ignore();
            ss >> third;
            
            string extra;
            if (getline(ss, extra, ';')) throw InvalidDataException("Too many fields");

            fleet.addMinivan(r, m, y, s, d, fuel, third == 1);
        } else if (type == "Electric") {
            double bat; int charge;
            ss >> bat; ss.ignore();
            ss >> charge;
            
            string extra;
            if (getline(ss, extra, ';')) throw InvalidDataException("Too many fields");

            fleet.addElectricCar(r, m, y, s, d, bat, charge);
        }
    } catch (const DuplicateException& e) {
        cout << "Error loading car (duplicate): " << e.what() << " | RegNumber: " << r << "\n";
        logAction("Failed to load car (duplicate): " + r, "ERROR");
    } catch (const InvalidDataException& e) {
        cout << "Error loading car (invalid data): " << e.what() << " | RegNumber: " << r << "\n";
        logAction("Failed to load car (invalid data): " + r, "ERROR");
    }
}

void FileManager::parseOrder(TaxiFleet& fleet, const string& line) {
    stringstream ss(line);
    string from, to;
    int p;
    getline(ss, from, ';');
    getline(ss, to, ';');
    ss >> p;
    fleet.addOrder(Order(from, to, p));
}

void FileManager::writeReportHeader(ofstream& file, const TaxiFleet& fleet) {
    file << "!TAXI FLEET REPORT!\n";
    file << "Generated at: " << getCurrentDateTime() << "\n\n";
}

void FileManager::writeReportCars(ofstream& file, const TaxiFleet& fleet) {
    file << "--- CARS ---\n";
    if (fleet.getCars().size() == 0) {
        file << "No cars in the fleet.\n";
    } else {
        for (int i = 0; i < fleet.getCars().size(); ++i) {
            Car* c = fleet.getCars().get(i);
            file << i + 1 << ". " << c->getType() 
                 << " | Model: " << c->getModel() 
                 << " | RegNumber: " << c->getRegNumber() 
                 << " | Seats: " << c->getSeats() << "\n";
        }
    }
    file << "\n";
}

void FileManager::writeReportOrders(ofstream& file, const TaxiFleet& fleet) {
    file << "--- ORDERS ---\n";
    if (fleet.getOrders().size() == 0) {
        file << "No orders in the fleet.\n";
    } else {
        for (int i = 0; i < fleet.getOrders().size(); ++i) {
            Order o = fleet.getOrders().get(i);
            file << i + 1 << ". From: " << o.getFromAddress() 
                 << " -> To: " << o.getToAddress() 
                 << " | Passengers: " << o.getPassengers() << "\n";
        }
    }
    file << "\n";
}

void FileManager::saveToFile(const TaxiFleet& fleet, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        logAction("Failed to open file for writing: " + filename, "ERROR");
        throw runtime_error("Could not open file for writing!");
    }

    file << "[CARS]\n";
    for (int i = 0; i < fleet.getCars().size(); ++i) {
        saveCar(file, fleet.getCars().get(i));
    }

    file << "[ORDERS]\n";
    for (int i = 0; i < fleet.getOrders().size(); ++i) {
        saveOrder(file, fleet.getOrders().get(i));
    }

    file.close();
    logAction("Saved state to " + filename, "INFO");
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

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        
        if (line == "[CARS]") { state = CARS; continue; }
        else if (line == "[ORDERS]") { state = ORDERS; continue; }

        if (state != NONE && line.find(';') == string::npos) {
            logAction("Skipped invalid line in file: " + line, "ERROR");
            continue; 
        }

        try {
            if (state == CARS) {
                parseCar(fleet, line);
            } else if (state == ORDERS) {
                parseOrder(fleet, line);
            }
        } catch (const exception& e) {
            cout << "Error loading line: " << e.what() << "\n";
            logAction("Skipped line due to error: " + string(e.what()), "ERROR");
        }
    }

    file.close();
    logAction("Loaded state from " + filename, "INFO");
}

void FileManager::generateReport(const TaxiFleet& fleet, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        logAction("Failed to open file for report: " + filename, "ERROR");
        throw runtime_error("Could not open file for report!");
    }

    writeReportHeader(file, fleet);
    writeReportCars(file, fleet);
    writeReportOrders(file, fleet);

    file.close();
    logAction("Generated report " + filename, "INFO");
}