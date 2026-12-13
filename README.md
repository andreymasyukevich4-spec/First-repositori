# Taxi Fleet Management System

**Student:** Andrey Masyukevich Aleksandrovich  
**Variant:** 17  

**About the project:**  
A C++ console application for managing a taxi fleet. The system allows users to add various types of cars (sedans, minivans, electric cars), create client orders, assign available cars to orders, and calculate the cost of a trip per kilometer.

---

### LAB 1: Adding Classes
Introduced the core classes: `Car`, `Order`, and the managing class `TaxiFleet`. Added a console menu for basic operations (adding cars and orders, viewing lists).

### LAB 2: Friend Functions and Operator Overloading
Implemented operator overloading and friend functions. Added comparison operators (`==`, `<`, `>`), input/output operators (`<<`, `>>`) for `Car` and `Order`, and operators `+=`, `-=` for `TaxiFleet`.

### LAB 3: Inheritance
Built a class hierarchy:
*   Base class: `Car`
*   Intermediate class: `PassengerCar` (for fuel-powered cars)
*   Derived classes: `Sedan`, `Minivan`, `ElectricCar`

### LAB 4: Polymorphism and Abstract Classes
Made the base class abstract by adding virtual methods (`print`, `readFrom`, `getType`). Implemented dynamic polymorphism through a collection of pointers (`vector<Car*>`) and added a specific calculation method (`calculateCostPerKm`) that behaves differently for each car type.

### LAB 5: Templates
Created a template class Collection<T> (instead of std::vector) and an external template function filterAndPrint. Implemented methods for adding, removing, searching (via lambda predicates), and printing. Demonstrated the template's independence from the data type using Car* and Order.

### LAB 6: Exceptions
Added custom exception classes (DuplicateException, InvalidDataException, NotFoundException, ConstraintException, OutOfRangeException). Implemented throw in methods for validation (e.g., duplicates, incorrect data) and try-catch blocks in the menu to handle errors gracefully without crashing the program.

### LAB 7: File I/O and Streams
Implemented file input/output operations using <fstream>. Created a FileManager class to save and load the fleet state (fleet_data.txt) and generate a text report (report.txt). Added a logging system (log.txt) that records actions like saving, loading, and generating reports. Implemented checks for file opening errors and handled data loading exceptions. The program automatically restores the saved state upon startup.

### LAB 8: Standard Template Library (STL)
Implemented an AnalyticsManager class to process fleet data using STL containers (vector, map, set) and algorithms (sort, find_if, min_element, max_element, count_if, for_each). Added functions for sorting cars, searching by criteria, calculating statistics, grouping by type, and managing unique drivers. Used lambda expressions for custom filtering and the erase-remove idiom for STL-based object deletion.

---

**SonarCloud Check:**  
[https://sonarcloud.io/organizations/andreymasyukevich4-spec/projects](https://sonarcloud.io/organizations/andreymasyukevich4-spec/projects)

**Build Command:**
```bash
g++ -std=c++17 -g -I. -Iinclude -Imenu/header main.cpp src/*.cpp menu/cpp/*.cpp -o program.exe
