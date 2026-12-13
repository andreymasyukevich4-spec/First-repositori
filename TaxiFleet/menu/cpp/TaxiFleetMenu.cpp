#include "../header/TaxiFleetMenu.h"
#include "../../include/TaxiFleet.h"
#include "../../include/Car.h"
#include "../../include/Sedan.h"
#include "../../include/Minivan.h"
#include "../../include/ElectricCar.h"
#include "../../include/Order.h"
#include "../../include/Utils.h"
#include "../../include/Collection.h"
#include "../../include/Exceptions/DuplicateException.h"
#include "../../include/Exceptions/InvalidDataException.h"
#include "../../include/Exceptions/NotFoundException.h"
#include "../../include/Exceptions/OutOfRangeException.h"
#include "../../include/Exceptions/ConstraintException.h"
#include "../../include/FileManager.h"
#include "../../include/AnalyticsManager.h"
#include <iostream>
#include <fstream>

using namespace std;

void addSedanMenu(TaxiFleet& fleet) {
    cout << "\n!Adding Sedan!\n";
    string r = readString("Enter Registration Number: ");
    string m = readString("Enter Model: ");
    int y = readYear("Enter Year: ");
    int s = readPositiveInt("Enter Seats: ");
    string d = readString("Enter Driver Name: ");
    double fuel = readPositiveInt("Enter Fuel Consumption (l/100km): ");
    int ski = readBool("Has ski hatch? (1-yes, 0-no): ");

    try {
        fleet.addSedan(r, m, y, s, d, fuel, ski == 1);
        cout << "Sedan successfully added!\n";
        FileManager::logAction("Added new Sedan: " + r, "INFO");
    } catch (const DuplicateException& e) {
        cout << "Error: " << e.what() << "\n";
        FileManager::logAction("Failed to add Sedan (duplicate): " + r, "ERROR");
    } catch (const InvalidDataException& e) {
        cout << "Error: " << e.what() << "\n";
        FileManager::logAction("Failed to add Sedan (invalid data): " + r, "ERROR");
    }
}

void addMinivanMenu(TaxiFleet& fleet) {
    cout << "\n!Adding Minivan!\n";
    string r = readString("Enter Registration Number: ");
    string m = readString("Enter Model: ");
    int y = readYear("Enter Year: ");
    int s = readPositiveInt("Enter Seats: ");
    string d = readString("Enter Driver Name: ");
    double fuel = readPositiveInt("Enter Fuel Consumption (l/100km): ");
    int third = readBool("Has third row? (1-yes, 0-no): ");

    try {
        fleet.addMinivan(r, m, y, s, d, fuel, third == 1);
        cout << "Minivan successfully added!\n";
        FileManager::logAction("Added new Minivan: " + r, "INFO");
    } catch (const DuplicateException& e) {
        cout << "Error: " << e.what() << "\n";
        FileManager::logAction("Failed to add Minivan (duplicate): " + r, "ERROR");
    } catch (const InvalidDataException& e) {
        cout << "Error: " << e.what() << "\n";
        FileManager::logAction("Failed to add Minivan (invalid data): " + r, "ERROR");
    }
}

void addElectricCarMenu(TaxiFleet& fleet) {
    cout << "\n!Adding ElectricCar!\n";
    string r = readString("Enter Registration Number: ");
    string m = readString("Enter Model: ");
    int y = readYear("Enter Year: ");
    int s = readPositiveInt("Enter Seats: ");
    string d = readString("Enter Driver Name: ");
    double battery = readPositiveInt("Enter Battery Capacity (kWh): ");
    int charge = readPositiveInt("Enter Charge Level (%): ");

    try {
        fleet.addElectricCar(r, m, y, s, d, battery, charge);
        cout << "ElectricCar successfully added!\n";
        FileManager::logAction("Added new ElectricCar: " + r, "INFO");
    } catch (const DuplicateException& e) {
        cout << "Error: " << e.what() << "\n";
        FileManager::logAction("Failed to add ElectricCar (duplicate): " + r, "ERROR");
    } catch (const InvalidDataException& e) {
        cout << "Error: " << e.what() << "\n";
        FileManager::logAction("Failed to add ElectricCar (invalid data): " + r, "ERROR");
    }
}

void addCarMenu(TaxiFleet& fleet) {
    cout << "\nWhich car to add?\n";
    cout << "1. Sedan\n";
    cout << "2. Minivan\n";
    cout << "3. ElectricCar\n";
    cout << "0. Cancel\n";
    cout << "Choice: ";
    int choice;
    if (!(cin >> choice)) {
        clearInput();
        cout << "Input error!\n";
        return;
    }
    clearInput();

    switch (choice) {
        case 1: addSedanMenu(fleet); break;
        case 2: addMinivanMenu(fleet); break;
        case 3: addElectricCarMenu(fleet); break;
        case 0: cout << "Cancelled.\n"; break;
        default: cout << "Invalid choice!\n";
    }
}

void addOrderMenu(TaxiFleet& fleet) {
    cout << "\n!Adding order!\n";
    string f = readString("Enter From Address: ");
    string to = readString("Enter To Address: ");
    int p = readPositiveInt("Enter Number of Passengers: ");
    fleet.addOrder(Order(f, to, p));
    cout << "Order successfully added!\n";
}

void checkOrderMenu(TaxiFleet& fleet) {
    if (fleet.getOrders().empty()) {
        cout << "No available orders.\n";
        return;
    }
    cout << "\n!Checking order against all cars!\n";
    cout << "Available orders: 0 to " << fleet.getOrders().size() - 1 << "\n";
    int idx = readIndex("Enter order index to check: ", fleet.getOrders().size());
    fleet.checkOrderForAllCars(idx);
}

void assignOrderMenu(TaxiFleet& fleet) {
    if (fleet.getOrders().empty()) {
        cout << "No available orders.\n";
        return;
    }
    cout << "\n!Assigning order!\n";
    cout << "Available orders: 0 to " << fleet.getOrders().size() - 1 << "\n";
    int idx = readIndex("Enter order index to assign: ", fleet.getOrders().size());
    try {
    fleet.assignOrder(idx);
    } catch (const ConstraintException& e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void editCarMenu(TaxiFleet& fleet) {
    if (fleet.getCars().empty()) {
        cout << "No available cars.\n";
        return;
    }
    cout << "\n!Editing car characteristics!\n";
    cout << "Available cars: 0 to " << fleet.getCars().size() - 1 << "\n";
    
    try {
        int idx = readIndex("Enter car index: ", fleet.getCars().size());

        Car* car = fleet.getCars().get(idx); // Используем get, так как теперь Collection
        cout << "\nCurrent car: " << car->getType() << "\n";

        cout << "\nWhat to change?\n";
        cout << "1. Seats\n";
        cout << "2. Model\n";
        cout << "3. Driver Name\n";
        cout << "4. Specific fields\n";
        cout << "Choice: ";
        int sub;
        if (cin >> sub) {
            clearInput();
            
            try {
                if (sub == 1) {
                    int seats = readPositiveInt("Enter new number of seats: ");
                    car->setSeats(seats); // Здесь может вылететь InvalidDataException
                    cout << "Seats updated!\n";
                } else if (sub == 2) {
                    string model = readString("Enter new model: ");
                    car->setModel(model);
                    cout << "Model updated!\n";
                } else if (sub == 3) {
                    string driver = readString("Enter new driver name: ");
                    car->setDriverName(driver);
                    cout << "Driver updated!\n";
                } else if (sub == 4) {
                    string type = car->getType();
                    if (type == "Sedan") {
                        Sedan* s = dynamic_cast<Sedan*>(car);
                        if (s) {
                            cout << "1. Ski hatch\n";
                            cout << "2. Fuel consumption\n";
                            cout << "Choice: ";
                            int c;
                            cin >> c;
                            clearInput();
                            if (c == 1) {
                                int val = readBool("Has ski hatch? (1-yes, 0-no): ");
                                s->setHasSkiHatch(val == 1);
                                cout << "Ski hatch updated!\n";
                            } else if (c == 2) {
                                double fuel = readPositiveInt("Enter new fuel consumption (l/100km): ");
                                s->setFuelConsumption(fuel);
                                cout << "Fuel consumption updated!\n";
                            }
                        }
                    } else if (type == "Minivan") {
                        Minivan* m = dynamic_cast<Minivan*>(car);
                        if (m) {
                            cout << "1. Third row\n";
                            cout << "2. Fuel consumption\n";
                            cout << "Choice: ";
                            int c;
                            cin >> c;
                            clearInput();
                            if (c == 1) {
                                int val = readBool("Has third row? (1-yes, 0-no): ");
                                m->setHasThirdRow(val == 1);
                                cout << "Third row updated!\n";
                            } else if (c == 2) {
                                double fuel = readPositiveInt("Enter new fuel consumption (l/100km): ");
                                m->setFuelConsumption(fuel);
                                cout << "Fuel consumption updated!\n";
                            }
                        }
                    } else if (type == "Electric") {
                        ElectricCar* e = dynamic_cast<ElectricCar*>(car);
                        if (e) {
                            cout << "1. Charge level\n";
                            cout << "2. Battery capacity\n";
                            cout << "Choice: ";
                            int c;
                            cin >> c;
                            clearInput();
                            if (c == 1) {
                                int charge = readPositiveInt("Enter new charge level (%): ");
                                e->setChargeLevel(charge);
                                cout << "Charge level updated!\n";
                            } else if (c == 2) {
                                double battery = readPositiveInt("Enter new battery capacity (kWh): ");
                                e->setBatteryCapacity(battery);
                                cout << "Battery capacity updated!\n";
                            }
                        }
                    }
                } else {
                    cout << "Invalid choice!\n";
                }
            } catch (const InvalidDataException& e) {
                cout << "Error: " << e.what() << "\n";
            } catch (const exception& e) {
                cout << "Unexpected error: " << e.what() << "\n";
            }
        } else {
            clearInput();
        }
    } catch (const OutOfRangeException& e) {
        cout << "Error: " << e.what() << "\n";
    } catch (const exception& e) {
        cout << "Unexpected error: " << e.what() << "\n";
    }
}

void editOrderMenu(TaxiFleet& fleet) {
    if (fleet.getOrders().empty()) {
        cout << "No available orders.\n";
        return;
    }
    cout << "\n!Editing order characteristics!\n";
    cout << "Available orders: 0 to " << fleet.getOrders().size() - 1 << "\n";
    int idx = readIndex("Enter order index: ", fleet.getOrders().size());

    cout << "\nWhat to change?\n";
    cout << "1. From Address\n";
    cout << "2. To Address\n";
    cout << "3. Passengers\n";
    cout << "Choice: ";
    int sub;
    if (cin >> sub) {
        clearInput();
        if (sub == 1) {
            string addr = readString("Enter new From Address: ");
            fleet.getOrders()[idx].setFromAddress(addr);
            cout << "From Address updated!\n";
        } else if (sub == 2) {
            string addr = readString("Enter new To Address: ");
            fleet.getOrders()[idx].setToAddress(addr);
            cout << "To Address updated!\n";
        } else if (sub == 3) {
            int p = readPositiveInt("Enter new number of passengers: ");
            fleet.getOrders()[idx].setPassengers(p);
            cout << "Passengers updated!\n";
        } else {
            cout << "Invalid choice!\n";
        }
    } else {
        clearInput();
    }
}

void removeCarMenu(TaxiFleet& fleet) {
    if (fleet.getCars().size() == 0) {
        cout << "No available cars.\n";
        return;
    }
    cout << "\n!Removing car!\n";
    cout << "Available cars: 0 to " << fleet.getCars().size() - 1 << "\n";
    for (int i = 0; i < fleet.getCars().size(); ++i) {
        cout << i << ". " << fleet.getCars().get(i)->getModel()
             << " (" << fleet.getCars().get(i)->getRegNumber() << ")\n";
    }
    int idx = readIndex("Enter car index to remove: ", fleet.getCars().size());
    Car* carToRemove = fleet.getCars().get(idx);
    fleet -= carToRemove;
}

void showInheritedFields(TaxiFleet& fleet) {
    cout << "\n=== ONLY INHERITED FIELDS ===\n";
    if (fleet.getCars().empty()) {
        cout << "No cars.\n";
        return;
    }
    for (size_t i = 0; i < fleet.getCars().size(); ++i) {
        Car* car = fleet.getCars()[i];
        cout << "--- Car " << i << " ---\n";
        cout << "Reg. number: " << car->getRegNumber() << "\n";
        cout << "Model: " << car->getModel() << "\n";
        cout << "Year: " << car->getYear() << "\n";
        cout << "Seats: " << car->getSeats() << "\n";
        cout << "Driver: " << car->getDriverName() << "\n";
    }
}

void showSpecificFields(TaxiFleet& fleet) {
    cout << "\n=== SPECIFIC FIELDS OF DERIVED TYPES ===\n";
    if (fleet.getCars().empty()) {
        cout << "No cars.\n";
        return;
    }
    for (size_t i = 0; i < fleet.getCars().size(); ++i) {
        Car* car = fleet.getCars()[i];
        string type = car->getType();
        cout << "--- " << type << " ---\n";
        if (type == "Sedan") {
            Sedan* s = dynamic_cast<Sedan*>(car);
            if (s) {
                cout << "Ski hatch: " << (s->getHasSkiHatch() ? "yes" : "no") << "\n";
            }
        } else if (type == "Minivan") {
            Minivan* m = dynamic_cast<Minivan*>(car);
            if (m) {
                cout << "Third row: " << (m->getHasThirdRow() ? "yes" : "no") << "\n";
            }
        } else if (type == "Electric") {
            ElectricCar* e = dynamic_cast<ElectricCar*>(car);
            if (e) {
                cout << "Battery capacity: " << e->getBatteryCapacity() << " kWh\n";
                cout << "Charge level: " << e->getChargeLevel() << "%\n";
                cout << "Range: " << e->calculateRange() << " km\n";
            }
        }
    }
}

void editCommonField(TaxiFleet& fleet) {
    if (fleet.getCars().empty()) {
        cout << "No cars.\n";
        return;
    }
    cout << "\n=== EDIT COMMON FIELD VIA INHERITED SETTER ===\n";
    for (size_t i = 0; i < fleet.getCars().size(); ++i) {
        cout << i << ". " << fleet.getCars()[i]->getModel()
             << " (" << fleet.getCars()[i]->getRegNumber() << ")\n";
    }
    int idx = readIndex("Select car index: ", fleet.getCars().size());
    Car* car = fleet.getCars()[idx];

    cout << "\nWhat to change?\n";
    cout << "1. Model\n";
    cout << "2. Driver\n";
    cout << "3. Year\n";
    cout << "Choice: ";
    int sub;
    cin >> sub;
    clearInput();

    if (sub == 1) {
        string model = readString("Enter new model: ");
        car->setModel(model);
        cout << "Model updated!\n";
    } else if (sub == 2) {
        string driver = readString("Enter new driver: ");
        car->setDriverName(driver);
        cout << "Driver updated!\n";
    } else if (sub == 3) {
        int year = readYear("Enter new year: ");
        car->setYear(year);
        cout << "Year updated!\n";
    } else {
        cout << "Invalid choice!\n";
    }
}

void showCommonFieldsViaGetter(TaxiFleet& fleet) {
    cout << "\n=== COMMON FIELDS VIA INHERITED GETTER ===\n";
    if (fleet.getCars().empty()) {
        cout << "No cars.\n";
        return;
    }
    for (size_t i = 0; i < fleet.getCars().size(); ++i) {
        Car* car = fleet.getCars()[i];
        cout << car->getModel() << "  " << car->getDriverName() << "\n";
    }
}

void showInheritanceDemo(TaxiFleet& fleet) {
    int choice;
    do {
        cout << "\n!INHERITANCE DEMONSTRATION!\n";
        cout << "1. Show only inherited fields\n";
        cout << "2. Show specific fields of derived types\n";
        cout << "3. Edit common field via inherited setter\n";
        cout << "4. Show common fields via inherited getter\n";
        cout << "0. Back\n";
        cout << "Choice: ";

        if (!(cin >> choice)) {
            clearInput();
            cout << "Input error!\n";
            continue;
        }
        clearInput();

        switch (choice) {
            case 1: showInheritedFields(fleet); break;
            case 2: showSpecificFields(fleet); break;
            case 3: editCommonField(fleet); break;
            case 4: showCommonFieldsViaGetter(fleet); break;
            case 0: break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);
}

void showPolymorphicCalculation(TaxiFleet& fleet) {
    cout << "\n!POLYMORPHIC CALCULATION (COST PER 1 KM)!\n";
    if (fleet.getCars().empty()) {
        cout << "No cars.\n";
        return;
    }
    for (size_t i = 0; i < fleet.getCars().size(); ++i) {
        Car* car = fleet.getCars()[i];
        cout << "Car: " << car->getModel() 
             << " (" << car->getType() << ")\n";
        cout << "  Cost per 1 km: " << car->calculateCostPerKm() << " c.u.\n";
    }
}

void showOperatorsDemo(TaxiFleet& fleet) {
    cout << "\n!OPERATOR OVERLOADING DEMONSTRATION!\n";

    if (fleet.getCars().size() < 2) {
        cout << "Minimum 2 cars required for demonstration.\n";
        return;
    }

    cout << "\n1. Car output via operator <<:\n";
    cout << *fleet.getCars()[0];
    cout << *fleet.getCars()[1];

    cout << "\n2. Comparing cars with ==, <, >:\n";
    if (*fleet.getCars()[0] == *fleet.getCars()[1]) {
        cout << "Cars are equal by number.\n";
    } else {
        cout << "Cars are different by number.\n";
    }

    if (*fleet.getCars()[0] < *fleet.getCars()[1]) {
        cout << "First car is smaller by seats.\n";
    } else if (*fleet.getCars()[0] > *fleet.getCars()[1]) {
        cout << "First car is larger by seats.\n";
    } else {
        cout << "Cars are equal by seats.\n";
    }

    cout << "\n3. Checking car suitability for order (friend function):\n";
    if (isSuitableForOrder(*fleet.getCars()[0], 3)) {
        cout << "Car 1 is suitable for 3 passengers.\n";
    } else {
        cout << "Car 1 is NOT suitable for 3 passengers.\n";
    }

    cout << "\n4. Demonstrating operator -= (removing a car):\n";
    cout << "Current car list:\n";
    for (size_t i = 0; i < fleet.getCars().size(); ++i) {
        cout << i << ". " << fleet.getCars()[i]->getModel()
             << " (" << fleet.getCars()[i]->getRegNumber() << ")\n";
    }

    int idx = readIndex("Select car index to remove: ", fleet.getCars().size());
    Car* carToRemove = fleet.getCars()[idx];

    cout << "\nRemoving car: " << carToRemove->getModel() << "...\n";
    fleet -= carToRemove;

    cout << "\nCar list after removal:\n";
    if (fleet.getCars().empty()) {
        cout << "List is empty.\n";
    } else {
        for (size_t i = 0; i < fleet.getCars().size(); ++i) {
            cout << i << ". " << fleet.getCars()[i]->getModel()
                 << " (" << fleet.getCars()[i]->getRegNumber() << ")\n";
        }
    }

    cout << "\n5. Attempting to remove a non-existent car:\n";
    Car* fakeCar = new Sedan("0000 XX-0", "Fake", 0, 0, "none", 0, false);
    fleet -= fakeCar;
    delete fakeCar;

    cout << "\n!END OF DEMONSTRATION!\n";
}

void showCollectionDemo(TaxiFleet& fleet) {
    Collection<Car*> carCollection;
    for (size_t i = 0; i < fleet.getCars().size(); ++i) {
        carCollection.add(fleet.getCars()[i]);
    }

    int choice;
    do {
        cout << "\n!TEMPLATE COLLECTION DEMO!\n";
        cout << "1. [print] Show all cars\n";
        cout << "2. [size] Show collection size\n";
        cout << "3. [get] Get car by index\n";
        cout << "4. [find] Find car by regNumber\n";
        cout << "5. [remove] Remove car by index\n";
        cout << "6. [clear] Clear collection\n";
        cout << "7. [filter] Filter cars (> 4 seats)\n";
        cout << "8. [orders] Demo with Orders collection\n";
        cout << "9. [add] Create and add new car\n"; 
        cout << "0. Back\n";
        cout << "Choice: ";

        if (!(cin >> choice)) {
            clearInput();
            continue;
        }
        clearInput();
        try {
        switch (choice) {
            case 1:
                cout << "\nAll cars in collection:\n";
                for (int i = 0; i < carCollection.size(); ++i) {
                    cout << *carCollection.get(i) << "\n";
                }
                break;
            case 2:
                cout << "Collection size: " << carCollection.size() << "\n";
                break;
            case 3: {
                if (carCollection.size() == 0) {
                    cout << "Collection is empty.\n";
                    break;
                }
                int idx;
                cout << "Enter index: ";
                cin >> idx;
                clearInput();
                cout << *carCollection.get(idx) << "\n";
                break;
            }
            case 4: {
                string searchNum = readString("Enter Registration Number to find: ");
                int foundIndex = carCollection.find([searchNum](Car* c) {
                    return c->getRegNumber() == searchNum;
                });
                            if (foundIndex == -1) {
                    throw NotFoundException("Car with this regNumber not found in collection!");
                }
                
                cout << "Found at index: " << foundIndex << "\n";
                cout << *carCollection.get(foundIndex) << "\n";
                break;
            }
            case 5: {
                if (carCollection.size() == 0) {
                    cout << "Collection is empty.\n";
                    break;
                }
                int idx = readIndex("Enter index to remove: ", carCollection.size());
                carCollection.remove(idx);
                cout << "Car removed from collection.\n";
                break;
            }
            case 6:
                carCollection.clear();
                cout << "Collection cleared.\n";
                break;
            case 7:
                cout << "\nFiltered cars (more than 4 seats):\n";
                filterAndPrint(carCollection, [](Car* c){
                    if (c->getSeats() > 4){
                        cout << *c << "\n";
                    }
                    return c->getSeats() > 4;
                });
                break;
            case 8: {
                Collection<Order> orderCollection;
                for (size_t i = 0; i < fleet.getOrders().size(); ++i) {
                    orderCollection.add(fleet.getOrders()[i]);
                }
                cout << "\nAll orders in collection:\n";
                orderCollection.print();

                cout << "\nSearch order by From Address:\n";
                string addr = readString("Enter address: ");
                int idx = orderCollection.find([addr](const Order& o) {
                    return o.getFromAddress() == addr;
                });
                if (idx != -1) {
                    cout << "Found at index: " << idx << "\n";
                    cout << orderCollection.get(idx) << "\n";
                } else {
                    cout << "Not found.\n";
                }
                break;
            }
            case 9: {
                cout << "\nWhich car to add?\n";
                cout << "1. Sedan\n";
                cout << "2. Minivan\n";
                cout << "3. ElectricCar\n";
                cout << "Choice: ";
                int typeChoice;
                cin >> typeChoice;
                clearInput();

                string r = readString("Enter Registration Number: ");
                string m = readString("Enter Model: ");
                int y = readYear("Enter Year: ");
                int s = readPositiveInt("Enter Seats: ");
                string d = readString("Enter Driver Name: ");

                if (typeChoice == 1) {
                    double fuel = readPositiveInt("Enter Fuel Consumption (l/100km): ");
                    int ski = readBool("Has ski hatch? (1-yes, 0-no): ");
                    carCollection.add(new Sedan(r, m, y, s, d, fuel, ski == 1));
                } else if (typeChoice == 2) {
                    double fuel = readPositiveInt("Enter Fuel Consumption (l/100km): ");
                    int third = readBool("Has third row? (1-yes, 0-no): ");
                    carCollection.add(new Minivan(r, m, y, s, d, fuel, third == 1));
                } else if (typeChoice == 3) {
                    double battery = readPositiveInt("Enter Battery Capacity (kWh): ");
                    int charge = readPositiveInt("Enter Charge Level (%): ");
                    carCollection.add(new ElectricCar(r, m, y, s, d, battery, charge));
                } else {
                    cout << "Invalid car type.\n";
                    break;
                }
                cout << "Car added to collection!\n";
                break;
            }
            case 0:
                break;
            default:
                cout << "Invalid choice!\n";
                }
            }
            catch (const NotFoundException& e) {
            cout << "Error: " << e.what() << "\n";
        } catch (const OutOfRangeException& e) {
            cout << "Error: " << e.what() << "\n";
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }

    } while (choice != 0);
}

void showTestExceptionsMenu(TaxiFleet& fleet) {
    int choice;
    do {
        cout << "\n!TEST EXCEPTIONS MENU!\n";
        cout << "1. Test Duplicate (Add new car with regNumber)\n";
        cout << "2. Test Invalid Data (Edit car year)\n";
        cout << "3. Test Not Found (Find car by regNumber)\n";
        cout << "4. Test Out of Range (Get car by bad index)\n";
        cout << "5. Test Constraint (Assign order with custom passengers)\n";
        cout << "0. Back\n";
        cout << "Choice: ";

        if (!(cin >> choice)) {
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1: {
                cout << "\n--- Duplicate Test ---\n";
                string r = readString("Enter Registration Number (try existing one): ");
                string m = readString("Enter Model: ");
                try {
                    fleet.addSedan(r, m, 2020, 4, "Test Driver", 10.0, false);
                    cout << "Sedan added successfully (no duplicate found).\n";
                } catch (const DuplicateException& e) {
                    cout << "SUCCESS: Caught error -> " << e.what() << "\n";
                }
                break;
            }
            case 2: {
                cout << "\n--- Invalid Data Test ---\n";
                if (fleet.getCars().empty()) {
                    cout << "No cars available. Add one first.\n";
                    break;
                }
                int idx = readIndex("Enter car index to edit: ", fleet.getCars().size());
                int y = readPositiveInt("Enter new Year (try 1800 to trigger error): ");
                try {
                    fleet.getCars().get(idx)->setYear(y);
                    cout << "Year updated successfully.\n";
                } catch (const InvalidDataException& e) {
                    cout << "SUCCESS: Caught error -> " << e.what() << "\n";
                }
                break;
            }
            case 3: {
                cout << "\n--- Not Found Test ---\n";
                string searchNum = readString("Enter Registration Number to find: ");
                int idx = fleet.getCars().find([searchNum](Car* c) { return c->getRegNumber() == searchNum; });
                if (idx == -1) {
                    try {
                        throw NotFoundException("Car not found in collection!");
                    } catch (const NotFoundException& e) {
                        cout << "SUCCESS: Caught error -> " << e.what() << "\n";
                    }
                } else {
                    cout << "Car found at index " << idx << ". (No exception).\n";
                }
                break;
            }
            case 4: {
                cout << "\n--- Out of Range Test ---\n";
                int idx;
                cout << "Enter index to get car (try 99): ";
                cin >> idx;
                clearInput();
                try {
                    Car* c = fleet.getCars().get(idx);
                    cout << "Got car: " << c->getModel() << "\n";
                } catch (const OutOfRangeException& e) {
                    cout << "SUCCESS: Caught error -> " << e.what() << "\n";
                }
                break;
            }
            case 5: {
                cout << "\n--- Constraint Test ---\n";
                int p = readPositiveInt("Enter number of passengers (try 99): ");
                string f = readString("Enter From Address: ");
                string to = readString("Enter To Address: ");
                Order newOrder(f, to, p);
                fleet.addOrder(newOrder);
                int lastIdx = fleet.getOrders().size() - 1;
                try {
                    fleet.assignOrder(lastIdx);
                } catch (const ConstraintException& e) {
                    cout << "SUCCESS: Caught error -> " << e.what() << "\n";
                }
                break;
            }
            case 0:
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);
}

void showFileMenu(TaxiFleet& fleet) {
    int choice;
    do {
        cout << "\n!FILE OPERATIONS!\n";
        cout << "1. Save current state to file\n";
        cout << "2. Load state from file\n";
        cout << "3. Generate text report\n";
        cout << "4. View log file\n";
        cout << "0. Back\n";
        cout << "Choice: ";

        if (!(cin >> choice)) { clearInput(); continue; }
        clearInput();

        try {
            switch (choice) {
                case 1: {
                    string filename = readString("Enter filename to save (e.g. my_fleet.txt): ");
                    FileManager::saveToFile(fleet, filename);
                    cout << "Data saved successfully to " << filename << ".\n";
                    break;
                }
                case 2: {
                    string filename = readString("Enter filename to load: ");
                    FileManager::loadFromFile(fleet, filename);
                    cout << "Data loaded successfully from " << filename << ".\n";
                    break;
                }
                case 3: {
                    string filename = readString("Enter report filename (e.g. report.txt): ");
                    FileManager::generateReport(fleet, filename);
                    cout << "Report generated successfully.\n";
                    break;
                }
                case 4: {
                    ifstream logFile("log.txt");
                    if (!logFile.is_open()) {
                        cout << "Log file is empty or not found.\n";
                        break;
                    }
                    string line;
                    cout << "\n--- LOG ---\n";
                    while (getline(logFile, line)) {
                        cout << line << "\n";
                    }
                    logFile.close();
                    break;
                }
                case 0: break;
                default: cout << "Invalid choice!\n";
            }
        } catch (const InvalidDataException& e) {
            cout << "Error: " << e.what() << "\n";
            FileManager::logAction("File load error: " + string(e.what()), "ERROR");
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
            FileManager::logAction("File operation error: " + string(e.what()), "ERROR");
        }
    } while (choice != 0);
}

void showAnalyticsMenu(TaxiFleet& fleet) {
    int choice;
    do {
        cout << "\n!STL ANALYTICS MENU!\n";
        cout << "1. Sort cars by seats (sort)\n";
        cout << "2. Find cars by model (find_if)\n";
        cout << "3. Show min/max seats (min_element, max_element)\n";
        cout << "4. Count cars with condition (count_if)\n";
        cout << "5. Group cars by type (map)\n";
        cout << "6. Show unique drivers (set)\n";
        cout << "7. Show general statistics\n";
        cout << "8. Add car (using STL)\n";
        cout << "9. Remove cars by model (using STL erase-remove)\n";
        cout << "0. Back\n";
        cout << "Choice: ";

        if (!(cin >> choice)) { clearInput(); continue; }
        clearInput();

        switch (choice) {
            case 1: AnalyticsManager::sortCarsBySeats(fleet); break;
            case 2: {
                string model = readString("Enter model to search: ");
                AnalyticsManager::findCarsByModel(fleet, model);
                break;
            }
            case 3: AnalyticsManager::getMinMaxSeats(fleet); break;
            case 4: {
                int minSeats = readPositiveInt("Enter min seats: ");
                AnalyticsManager::countCarsWithCondition(fleet, minSeats);
                break;
            }
            case 5: AnalyticsManager::groupCarsByType(fleet); break;
            case 6: AnalyticsManager::getUniqueDrivers(fleet); break;
            case 7: AnalyticsManager::printStatistics(fleet); break;
            case 8: {
                cout << "\nWhich car to add?\n";
                cout << "1. Sedan\n2. Minivan\n3. ElectricCar\nChoice: ";
                int typeChoice;
                cin >> typeChoice;
                clearInput();

                string r = readString("Enter Registration Number: ");
                string m = readString("Enter Model: ");
                int y = readYear("Enter Year: ");
                int s = readPositiveInt("Enter Seats: ");
                string d = readString("Enter Driver Name: ");

                if (typeChoice == 1) {
                    double fuel = readPositiveInt("Enter Fuel Consumption: ");
                    int ski = readBool("Has ski hatch? (1-yes, 0-no): ");
                    AnalyticsManager::addCarSTL(fleet, new Sedan(r, m, y, s, d, fuel, ski == 1));
                } else if (typeChoice == 2) {
                    double fuel = readPositiveInt("Enter Fuel Consumption: ");
                    int third = readBool("Has third row? (1-yes, 0-no): ");
                    AnalyticsManager::addCarSTL(fleet, new Minivan(r, m, y, s, d, fuel, third == 1));
                } else if (typeChoice == 3) {
                    double bat = readPositiveInt("Enter Battery Capacity: ");
                    int charge = readPositiveInt("Enter Charge Level: ");
                    AnalyticsManager::addCarSTL(fleet, new ElectricCar(r, m, y, s, d, bat, charge));
                }
                break;
            }
            case 9: {
                string model = readString("Enter model to remove: ");
                AnalyticsManager::removeCarsByModelSTL(fleet, model);
                break;
            }
            case 0: break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);
}

void showTaxiFleetMenu(TaxiFleet& fleet) {
    int choice;
    do {
        cout << "\n!TAXIFLEET MENU!\n";
        cout << "1. Show all cars\n";
        cout << "2. Show all orders\n";
        cout << "3. Add car\n";
        cout << "4. Add order\n";
        cout << "5. Check order against all cars\n";
        cout << "6. Assign order to car\n";
        cout << "7. Edit car characteristics\n";
        cout << "8. Edit order characteristics\n";
        cout << "9. Remove car from fleet\n";
        cout << "10. Operator overloading demonstration (<, >, ==, <<, >>)\n";
        cout << "11. Inheritance demonstration\n";
        cout << "12. Polymorphic calculation\n";
        cout << "13. Template Collection demonstration\n";
        cout << "14. Test Exceptions\n";
        cout << "15. File Operations\n";
        cout << "16. STL Analytics\n";
        cout << "0. Back to Main Menu\n";
        cout << "Choice: ";

        if (!(cin >> choice)) {
            cout << "Input error! Please enter a number.\n";
            clearInput();
            continue;
        };
        clearInput();

        switch (choice) {
            case 1: fleet.printAllCars(); break;
            case 2: fleet.printAllOrders(); break;
            case 3: addCarMenu(fleet); break;
            case 4: addOrderMenu(fleet); break;
            case 5: checkOrderMenu(fleet); break;
            case 6: assignOrderMenu(fleet); break;
            case 7: editCarMenu(fleet); break;
            case 8: editOrderMenu(fleet); break;
            case 9: removeCarMenu(fleet); break;
            case 10: showOperatorsDemo(fleet); break;
            case 11: showInheritanceDemo(fleet); break;
            case 12: showPolymorphicCalculation(fleet); break;
            case 13: showCollectionDemo(fleet); break;
            case 14: showTestExceptionsMenu(fleet); break;
            case 15: showFileMenu(fleet); break;
            case 16: showAnalyticsMenu(fleet); break;
            case 0: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);
}