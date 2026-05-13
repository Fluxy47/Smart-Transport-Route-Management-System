#pragma once
#include <iostream>
#include "Queue.h"
using namespace std;

struct Bus {
    int id;
    int routeId;          // which route this bus is currently serving
    int capacity;         // max passengers allowed
    Queue onboardQueue;   // passengers currently on this bus

    Bus() : id(-1), routeId(-1), capacity(5) {}
    Bus(int id, int routeId, int cap = 5)
        : id(id), routeId(routeId), capacity(cap) {}

    bool isFull()  const { return onboardQueue.getSize() >= capacity; }
    bool isEmpty() const { return onboardQueue.isEmpty(); }
    int  seatsLeft() const { return capacity - onboardQueue.getSize(); }

    // Board one passenger from a stop queue into this bus
    // Returns true if boarded, false if bus full
    bool boardPassenger(Queue& stopQueue) {
        if (isFull()) return false;
        if (stopQueue.isEmpty()) return false;
        Passenger p = stopQueue.dequeue();
        onboardQueue.enqueue(p);
        cout << "    ✓ Boarded: " << p.name
             << "  (going to Stop #" << p.destinationStopId << ")" << endl;
        return true;
    }

    // Drop off passengers whose destination matches current stop
    void dropOffPassengers(int currentStopId) {
        Queue temp;
        bool anyDropped = false;

        while (!onboardQueue.isEmpty()) {
            Passenger p = onboardQueue.dequeue();
            if (p.destinationStopId == currentStopId) {
                cout << "    ✓ Dropped off: " << p.name << " at Stop #"
                     << currentStopId << endl;
                anyDropped = true;
            } else {
                temp.enqueue(p);   // stays on bus
            }
        }

        // Put remaining passengers back
        while (!temp.isEmpty())
            onboardQueue.enqueue(temp.dequeue());

        if (!anyDropped)
            cout << "    (no passengers dropped off here)" << endl;
    }

    void displayStatus() const {
        cout << "  Bus #" << id << " | Route #" << routeId
             << " | Seats: " << onboardQueue.getSize()
             << "/" << capacity << endl;
        if (onboardQueue.isEmpty()) {
            cout << "    (empty)" << endl;
        } else {
            onboardQueue.display();
        }
    }
};
