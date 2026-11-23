#include "../include/FileManager.h"
#include "../include/Sedan.h"
#include "../include/Minivan.h"
#include "../include/ElectricCar.h"
#include "../include/Exceptions/InvalidDataException.h"
#include "../include/Exceptions/DuplicateException.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

void FileManager::saveToFile(const TaxiFleet& fleet, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Could not open file for writing!");
    }

    for (int i = 0; i < fleet.getCars().size(); ++i) {
        Car* car = fleet.getCars().get(i);
        string type = car->getType();
        file << type << ";"
             << car->getRegNumber() << ";"
             << car->getModel() << ";"
             << car->getYear() << ";"
             << car->getSeats() << ";"
             << car->getDriverName();

        if (type == "Sedan") {
            Sedan* s = dynamic_cast<Sedan*>(car);
            file << ";" << s->getFuelConsumption() << ";" << s->getHasSkiHatch();
        } else if (type == "Minivan") {
            Minivan* m = dynamic_cast<Minivan*>(car);
            file << ";" << m->getFuelConsumption() << ";" << m->getHasThirdRow();
        } else if (type == "Electric") {
            ElectricCar* e = dynamic_cast<ElectricCar*>(car);
            file << ";" << e->getBatteryCapacity() << ";" << e->getChargeLevel();
        }
        file << "\n";
    }

    for (int i = 0; i < fleet.getOrders().size(); ++i) {
        Order o = fleet.getOrders().get(i);
        file << "ORDER;"
             << o.getFromAddress() << ";"
             << o.getToAddress() << ";"
             << o.getPassengers() << "\n";
    }

    file.close();
    logAction("Saved state to " + filename, "log.txt");
}

void FileManager::loadFromFile(TaxiFleet& fleet, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Could not open file for reading!");
    }

    fleet.getCars().clear();
    fleet.getOrders().clear();

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string type, r, m, d, temp;
        int y, s;

        getline(ss, type, ';');

        if (type == "ORDER") {
            string from, to;
            int p;
            getline(ss, from, ';');
            getline(ss, to, ';');
            ss >> p;
            fleet.addOrder(Order(from, to, p));
        } else {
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
                cout << "Skipping duplicate car: " << r << "\n";
            } catch (const InvalidDataException& e) {
                cout << "Skipping invalid car data: " << r << "\n";
            }
        }
    }
    file.close();
    logAction("Loaded state from " + filename, "log.txt");
}

void FileManager::generateReport(const TaxiFleet& fleet, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Could not open file for report!");
    }

    file << "=== TAXI FLEET REPORT ===\n\n";
    file << "Total cars: " << fleet.getCars().size() << "\n";
    file << "Total orders: " << fleet.getOrders().size() << "\n\n";

    file << "--- Cars ---\n";
    for (int i = 0; i < fleet.getCars().size(); ++i) {
        Car* c = fleet.getCars().get(i);
        file << c->getType() << ": " << c->getModel() << " (" << c->getRegNumber() << ")\n";
    }

    file.close();
    logAction("Generated report " + filename, "log.txt");
}

void FileManager::logAction(const string& action, const string& filename) {
    ofstream file(filename, ios::app);
    if (file.is_open()) {
        file << action << "\n";
        file.close();
    }
}