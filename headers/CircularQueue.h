#pragma once
#include <iostream>
using namespace std;

// Stores route IDs in a circular rotation
// When a bus finishes a route, it goes to the back — circular scheduling

class CircularQueue {
private:
    int* data;
    int front, rear, size, capacity;

public:
    CircularQueue(int cap = 10) : front(0), rear(0), size(0), capacity(cap) {
        data = new int[cap];
    }

    ~CircularQueue() { delete[] data; }

    bool enqueue(int routeId) {
        if (isFull()) {
            cout << "Bus rotation queue full." << endl;
            return false;
        }
        data[rear] = routeId;
        rear = (rear + 1) % capacity;  // wrap around
        size++;
        return true;
    }

    int dequeue() {
        if (isEmpty()) {
            cout << "No buses in rotation." << endl;
            return -1;
        }
        int val = data[front];
        front = (front + 1) % capacity;  // wrap around
        size--;
        return val;
    }

    // Rotate: take front bus, serve it, put it back at rear
    int rotate() {
        if (isEmpty()) return -1;
        int routeId = dequeue();
        enqueue(routeId);   // goes back into rotation
        return routeId;
    }

    bool isEmpty() const { return size == 0; }
    bool isFull()  const { return size == capacity; }
    int  getSize() const { return size; }

    void display() const {
        if (isEmpty()) { cout << "  (no buses in rotation)" << endl; return; }
        cout << "  Bus rotation order: ";
        int i = front, count = 0;
        while (count < size) {
            cout << "Route#" << data[i];
            if (count < size - 1) cout << " → ";
            i = (i + 1) % capacity;
            count++;
        }
        cout << " (circular)" << endl;
    }
};
