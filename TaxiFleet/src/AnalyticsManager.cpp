#include "../include/AnalyticsManager.h"
#include "../include/Sedan.h"
#include "../include/Minivan.h"
#include "../include/ElectricCar.h"
#include <algorithm>
#include <iostream>
#include <iomanip>

using namespace std;

void AnalyticsManager::addCarSTL(TaxiFleet& fleet, Car* car) {
    fleet.getCars().add(car);
    cout << "Car added using STL container method.\n";
}

vector<Car*> AnalyticsManager::getVectorCopy(const TaxiFleet& fleet) {
    vector<Car*> vec;
    for (int i = 0; i < fleet.getCars().size(); ++i) {
        vec.push_back(fleet.getCars().get(i));
    }
    return vec;
}

void AnalyticsManager::removeCarsByModelSTL(TaxiFleet& fleet, const string& model) {
    
    vector<Car*> vec = getVectorCopy(fleet);
    
    auto it = remove_if(vec.begin(), vec.end(), [&model](Car* car) {
        return car->getModel() == model;
    });
    
    int removedCount = distance(it, vec.end());
    vec.erase(it, vec.end());

    fleet.getCars().clear();
    for (Car* c : vec) {
        fleet.getCars().add(c);
    }

    cout << "Removed " << removedCount << " cars with model: " << model << "\n";
}

void AnalyticsManager::sortCarsBySeats(TaxiFleet& fleet) {
    sort(fleet.getCars().begin(), fleet.getCars().end(), [](Car* a, Car* b) {
        return a->getSeats() > b->getSeats();
    });
    cout << "Cars sorted by seats (descending).\n";
}

void AnalyticsManager::findCarsByModel(const TaxiFleet& fleet, const string& model) {
    auto it = find_if(fleet.getCars().begin(), fleet.getCars().end(), [&model](Car* car) {
        return car->getModel() == model;
    });

    if (it == fleet.getCars().end()) {
        cout << "No cars found with model: " << model << "\n";
        return;
    }

    cout << "First found car with model " << model << ":\n";
    cout << "  " << (*it)->getRegNumber() << " (" << (*it)->getType() << ")\n";

    cout << "\nAll cars with model " << model << ":\n";
    for_each(fleet.getCars().begin(), fleet.getCars().end(), [&model](Car* car) {
        if (car->getModel() == model) {
            cout << "  " << car->getRegNumber() << " (" << car->getType() << ")\n";
        }
    });
}

void AnalyticsManager::getMinMaxSeats(const TaxiFleet& fleet) {
    if (fleet.getCars().size() == 0) { cout << "No cars.\n"; return; }
    
    auto minIt = min_element(fleet.getCars().begin(), fleet.getCars().end(), [](Car* a, Car* b) {
        return a->getSeats() < b->getSeats();
    });
    auto maxIt = max_element(fleet.getCars().begin(), fleet.getCars().end(), [](Car* a, Car* b) {
        return a->getSeats() < b->getSeats();
    });

    cout << "Min seats: " << (*minIt)->getSeats() << " (" << (*minIt)->getModel() << ")\n";
    cout << "Max seats: " << (*maxIt)->getSeats() << " (" << (*maxIt)->getModel() << ")\n";
}

void AnalyticsManager::countCarsWithCondition(const TaxiFleet& fleet, int minSeats) {
    int count = count_if(fleet.getCars().begin(), fleet.getCars().end(), [minSeats](Car* car) {
        return car->getSeats() >= minSeats;
    });
    cout << "Cars with seats >= " << minSeats << ": " << count << "\n";
}

void AnalyticsManager::groupCarsByType(const TaxiFleet& fleet) {
    map<string, vector<Car*>> groupedCars;
    for_each(fleet.getCars().begin(), fleet.getCars().end(), [&](Car* car) {
        groupedCars[car->getType()].push_back(car);
    });

    cout << "Cars grouped by type:\n";
    for (const auto& pair : groupedCars) {
        cout << "  " << pair.first << " (" << pair.second.size() << ")\n";
        for (Car* car : pair.second ) {
            cout << "    - " << car->getRegNumber() << "\n";
        }
    }
}

void AnalyticsManager::getUniqueDrivers(const TaxiFleet& fleet) {
    set<string> drivers;
    for_each(fleet.getCars().begin(), fleet.getCars().end(), [&](Car* car) {
        drivers.insert(car->getDriverName());
    });

    cout << "Unique drivers (" << drivers.size() << "):\n";
    for (const auto& driver : drivers) {
        cout << "  " << driver << "\n";
    }
}

void AnalyticsManager::printStatistics(const TaxiFleet& fleet) {
    cout << "\n!STATISTICS!\n";
    cout << "Total cars: " << fleet.getCars().size() << "\n";
    cout << "Total orders: " << fleet.getOrders().size() << "\n";
    
    if (fleet.getCars().size() > 0) {
        double totalSeats = 0;
        for_each(fleet.getCars().begin(), fleet.getCars().end(), [&](Car* car) {
            totalSeats += car->getSeats();
        });
        cout << "Average seats per car: " << fixed << setprecision(2) << (totalSeats / fleet.getCars().size()) << "\n";
    }
}