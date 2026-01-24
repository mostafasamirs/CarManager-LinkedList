#include <iostream>
#include <string>
#include "List.h"

namespace {

enum MenuOption {
    AddCar = 1,
    RemoveCar,
    ShowAll,
    SearchCar,
    CountCars,
    DeleteAll,
    AddFirst,
    AddAfter,
    AddBefore,
    DeleteFirst,
    DeleteLast,
    UpdateCar,
    ShowFirst,
    ShowLast,
    GoToFirst,
    GoToNext,
    GoToEnd,
    DeleteByName,
    ShowByPriceRange,
    TotalPrice,
    MostExpensive,
    CountAbovePrice,
    Exit = 23
};

using CarList = List<int, std::string>;

std::string readCarData() {
    std::string model;
    int price;
    std::cout << "car model: ";
    std::getline(std::cin, model);
    std::cout << "car price: ";
    std::cin >> price;
    return model + " - " + std::to_string(price);
}

void printMenu() {
    std::cout << "\nCar Manager\n"
                 "1- add car\n2- remove car\n3- show all cars\n4- search car\n"
                 "5- count cars\n6- delete all\n7- add car at first\n8- add car after\n"
                 "9- add car before\n10- delete first car\n11- delete last car\n"
                 "12- update car info\n13- show first car\n14- show last car\n"
                 "15- go to first\n16- go to next\n17- go to end\n18- delete by name\n"
                 "19- show by price range\n20- calculate total price\n21- show most expensive car\n"
                 "22- count cars above price\n23- exit\nenter: ";
}

void handleAddCar(CarList& cars, int& nextId) {
    std::string data = readCarData();
    cars.insertEnd(nextId, data);
    std::cout << "added id=" << nextId << "\n";
    nextId++;
}

void handleRemoveCar(CarList& cars) {
    if (cars.listIsEmpty()) {
        std::cout << "no cars!\n";
        return;
    }
    int id;
    std::cout << "which id? ";
    std::cin >> id;
    if (cars.search(id)) {
        cars.deleteNode();
        std::cout << "done\n";
    } else {
        std::cout << "cant find it\n";
    }
}

void handleShowAll(CarList& cars) {
    if (cars.listIsEmpty())
        std::cout << "empty\n";
    else
        cars.traverse();
}

void handleSearchCar(CarList& cars) {
    int id;
    std::cout << "id? ";
    std::cin >> id;
    if (cars.search(id)) {
        std::string data;
        cars.retrieveData(data);
        std::cout << "car: " << data << "\n";
    } else {
        std::cout << "not found\n";
    }
}

void handleCountCars(CarList& cars) {
    std::cout << "you have " << cars.listSize() << " cars\n";
}

void handleDeleteAll(CarList& cars, int& nextId) {
    cars.makeListEmpty();
    nextId = 1;
    std::cout << "all deleted\n";
}

void handleAddFirst(CarList& cars, int& nextId) {
    std::string data = readCarData();
    cars.insertFirst(nextId, data);
    std::cout << "added id=" << nextId << " at first\n";
    nextId++;
}

bool handleAddAfter(CarList& cars, int& nextId) {
    if (cars.listIsEmpty()) {
        std::cout << "list is empty, use add car instead\n";
        return false;
    }
    int refId;
    std::cout << "after which id? ";
    std::cin >> refId;
    std::cin.ignore();
    if (!cars.search(refId)) {
        std::cout << "id not found\n";
        return false;
    }
    std::string data = readCarData();
    cars.insertAfter(nextId, data);
    std::cout << "added id=" << nextId << " after id=" << refId << "\n";
    nextId++;
    return true;
}

bool handleAddBefore(CarList& cars, int& nextId) {
    if (cars.listIsEmpty()) {
        std::cout << "list is empty, use add car instead\n";
        return false;
    }
    int refId;
    std::cout << "before which id? ";
    std::cin >> refId;
    std::cin.ignore();
    if (!cars.search(refId)) {
        std::cout << "id not found\n";
        return false;
    }
    std::string data = readCarData();
    cars.insertBefore(nextId, data);
    std::cout << "added id=" << nextId << " before id=" << refId << "\n";
    nextId++;
    return true;
}

void handleDeleteFirst(CarList& cars) {
    if (cars.listIsEmpty())
        std::cout << "no cars to delete\n";
    else {
        cars.deleteFirst();
        std::cout << "first car deleted\n";
    }
}

void handleDeleteLast(CarList& cars) {
    if (cars.listIsEmpty())
        std::cout << "no cars to delete\n";
    else {
        cars.deleteEnd();
        std::cout << "last car deleted\n";
    }
}

void handleUpdateCar(CarList& cars) {
    if (cars.listIsEmpty()) {
        std::cout << "no cars!\n";
        return;
    }
    int id;
    std::cout << "which id? ";
    std::cin >> id;
    std::cin.ignore();
    if (!cars.search(id)) {
        std::cout << "cant find it\n";
        return;
    }
    std::cout << "new car model: ";
    std::string model;
    std::getline(std::cin, model);
    std::cout << "new car price: ";
    int price;
    std::cin >> price;
    cars.updateData(model + " - " + std::to_string(price));
    std::cout << "updated\n";
}

void handleShowFirst(CarList& cars) {
    if (cars.listIsEmpty()) {
        std::cout << "no cars\n";
        return;
    }
    cars.toFirst();
    std::string data;
    cars.retrieveData(data);
    std::cout << "first car: [" << cars.retrieveKey() << "] " << data << "\n";
}

void handleShowLast(CarList& cars) {
    if (cars.listIsEmpty()) {
        std::cout << "no cars\n";
        return;
    }
    cars.toEnd();
    std::string data;
    cars.retrieveData(data);
    std::cout << "last car: [" << cars.retrieveKey() << "] " << data << "\n";
}

void handleGoToFirst(CarList& cars) {
    if (cars.listIsEmpty())
        std::cout << "list is empty\n";
    else {
        cars.toFirst();
        std::cout << "moved to first car\n";
    }
}

void handleGoToNext(CarList& cars) {
    if (cars.listIsEmpty())
        std::cout << "list is empty\n";
    else if (cars.atEnd())
        std::cout << "already at end\n";
    else {
        cars.advance();
        std::cout << "moved to next\n";
    }
}

void handleGoToEnd(CarList& cars) {
    if (cars.listIsEmpty())
        std::cout << "list is empty\n";
    else {
        cars.toEnd();
        std::cout << "moved to end\n";
    }
}

void handleDeleteByName(CarList& cars) {
    if (cars.listIsEmpty()) {
        std::cout << "no cars!\n";
        return;
    }
    std::string name;
    std::cout << "car name? ";
    std::getline(std::cin, name);
    if (cars.deleteByData(name))
        std::cout << "deleted\n";
    else
        std::cout << "not found\n";
}

void handleShowByPriceRange(CarList& cars) {
    if (cars.listIsEmpty()) {
        std::cout << "no cars!\n";
        return;
    }
    int minP, maxP;
    std::cout << "min price? ";
    std::cin >> minP;
    std::cout << "max price? ";
    std::cin >> maxP;
    std::cin.ignore();
    cars.traverseByRange(minP, maxP);
}

void handleTotalPrice(CarList& cars) {
    if (cars.listIsEmpty())
        std::cout << "no cars!\n";
    else
        std::cout << "total price: " << cars.calculateTotalPrice() << "\n";
}

void handleMostExpensive(CarList& cars) {
    if (cars.listIsEmpty())
        std::cout << "no cars!\n";
    else
        std::cout << "most expensive car: " << cars.getMostExpensiveCar() << "\n";
}

void handleCountAbovePrice(CarList& cars) {
    if (cars.listIsEmpty()) {
        std::cout << "no cars!\n";
        return;
    }
    int threshold;
    std::cout << "enter price: ";
    std::cin >> threshold;
    std::cout << "cars above " << threshold << ": " << cars.countCarsAbovePrice(threshold) << "\n";
}

} // namespace

int main() {
    CarList cars;
    int nextCarId = 1;
    bool shouldExit = false;

    std::cout << "Car Manager Program\n";
    while (!shouldExit) {
        printMenu();
        int choice;
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
        case AddCar:
            handleAddCar(cars, nextCarId);
            break;
        case RemoveCar:
            handleRemoveCar(cars);
            break;
        case ShowAll:
            handleShowAll(cars);
            break;
        case SearchCar:
            handleSearchCar(cars);
            break;
        case CountCars:
            handleCountCars(cars);
            break;
        case DeleteAll:
            handleDeleteAll(cars, nextCarId);
            break;
        case AddFirst:
            handleAddFirst(cars, nextCarId);
            break;
        case AddAfter:
            handleAddAfter(cars, nextCarId);
            break;
        case AddBefore:
            handleAddBefore(cars, nextCarId);
            break;
        case DeleteFirst:
            handleDeleteFirst(cars);
            break;
        case DeleteLast:
            handleDeleteLast(cars);
            break;
        case UpdateCar:
            handleUpdateCar(cars);
            break;
        case ShowFirst:
            handleShowFirst(cars);
            break;
        case ShowLast:
            handleShowLast(cars);
            break;
        case GoToFirst:
            handleGoToFirst(cars);
            break;
        case GoToNext:
            handleGoToNext(cars);
            break;
        case GoToEnd:
            handleGoToEnd(cars);
            break;
        case DeleteByName:
            handleDeleteByName(cars);
            break;
        case ShowByPriceRange:
            handleShowByPriceRange(cars);
            break;
        case TotalPrice:
            handleTotalPrice(cars);
            break;
        case MostExpensive:
            handleMostExpensive(cars);
            break;
        case CountAbovePrice:
            handleCountAbovePrice(cars);
            break;
        case Exit:
            std::cout << "bye\n";
            shouldExit = true;
            break;
        default:
            std::cout << "wrong!\n";
        }
    }
    return 0;
}
