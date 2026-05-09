#pragma once
#include <string>
using namespace std;

struct BusStop {
    int id;
    string name;
    int passengerCount;   // used later for sorting routes by load

    BusStop() : id(-1), name(""), passengerCount(0) {}
    BusStop(int id, string name) : id(id), name(name), passengerCount(0) {}

    void display() const {
        cout << "[Stop #" << id << "] " << name
             << "  (Waiting: " << passengerCount << ")" << endl;
    }
};
