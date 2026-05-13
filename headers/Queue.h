#pragma once
#include <iostream>
#include "Passenger.h"
using namespace std;

struct QNode {
    Passenger passenger;
    QNode* next;
    QNode(Passenger p) : passenger(p), next(nullptr) {}
};

class Queue {
private:
    QNode* front;
    QNode* rear;
    int size;

public:
    Queue() : front(nullptr), rear(nullptr), size(0) {}

    // Deep copy — walk the original chain and re-enqueue each passenger
    Queue(const Queue& other) : front(nullptr), rear(nullptr), size(0) {
        QNode* curr = other.front;
        while (curr) { enqueue(curr->passenger); curr = curr->next; }
    }

    Queue& operator=(const Queue& other) {
        if (this == &other) return *this;
        while (!isEmpty()) dequeue();
        QNode* curr = other.front;
        while (curr) { enqueue(curr->passenger); curr = curr->next; }
        return *this;
    }

    ~Queue() {
        while (!isEmpty()) dequeue();
    }

    void enqueue(Passenger p) {
        QNode* newNode = new QNode(p);
        if (!rear) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        size++;
    }

    Passenger dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return Passenger();
        }
        QNode* temp = front;
        Passenger p = temp->passenger;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        size--;
        return p;
    }

    Passenger peek() const {
        if (isEmpty()) return Passenger();
        return front->passenger;
    }

    bool isEmpty() const { return front == nullptr; }
    int getSize() const { return size; }

    void display() const {
        if (isEmpty()) { cout << "  (no passengers waiting)" << endl; return; }
        QNode* curr = front;
        while (curr) {
            cout << "  ";
            curr->passenger.display();
            curr = curr->next;
        }
    }
};
