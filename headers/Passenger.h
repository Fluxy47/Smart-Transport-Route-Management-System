#pragma once
#include <string>
using namespace std;

struct Passenger {
    int id;
    string name;
    int destinationStopId;

    Passenger() : id(-1), name(""), destinationStopId(-1) {}
    Passenger(int id, string name, int dest)
        : id(id), name(name), destinationStopId(dest) {}

    void display() const {
        cout << "[Passenger #" << id << "] " << name
             << "  -> Stop #" << destinationStopId << endl;
    }
};
