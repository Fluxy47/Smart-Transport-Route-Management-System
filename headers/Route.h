#pragma once
#include <string>
#include <iostream>
#include "LinkedList.h"
#include "DoublyLinkedList.h"
using namespace std;

struct Route {
    int id;
    string name;
    int totalPassengerLoad;    // sum of passengerCount across all stops — used for sorting
    LinkedList       stopList; // for traversal / searching stops
    DoublyLinkedList dllStops; // for forward/backward display

    Route() : id(-1), name(""), totalPassengerLoad(0) {}
    Route(int id, string name) : id(id), name(name), totalPassengerLoad(0) {}

    void addStop(BusStop s) {
        stopList.addStop(s);
        dllStops.addStop(s);
        totalPassengerLoad += s.passengerCount;
    }

    void displayForward()  const { dllStops.displayForward(); }
    void displayBackward() const { dllStops.displayBackward(); }

    void displayInfo() const {
        cout << "Route #" << id << " — " << name
             << "  [Load: " << totalPassengerLoad << "]" << endl;
        stopList.display();
    }
};
