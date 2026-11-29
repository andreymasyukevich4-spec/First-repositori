#include "include/TaxiFleet.h"
#include "menu/header/MainMenu.h"
#include "include/Collection.h"
#include "include/FileManager.h"
#include <iostream>
#include <limits>

using namespace std;

int main() {
    TaxiFleet fleet;

    try {
        FileManager::loadFromFile(fleet, "fleet_data.txt");
        cout << "Previous state loaded from fleet_data.txt.\n";
    } catch (...) {
        cout << "Starting fresh (no saved data).\n";
       
    }
    
    showMainMenu(fleet);
    
}