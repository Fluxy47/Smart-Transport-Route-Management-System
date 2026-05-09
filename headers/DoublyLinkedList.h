#pragma once
#include <iostream>
#include "BusStop.h"
using namespace std;

struct DLLNode {
    BusStop stop;
    DLLNode* prev;
    DLLNode* next;
    DLLNode(BusStop s) : stop(s), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList {
private:
    DLLNode* head;
    DLLNode* tail;
    int size;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

    DoublyLinkedList(const DoublyLinkedList& other) : head(nullptr), tail(nullptr), size(0) {
        DLLNode* curr = other.head;
        while (curr) { addStop(curr->stop); curr = curr->next; }
    }

    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
        if (this == &other) return *this;
        DLLNode* curr = head;
        while (curr) { DLLNode* t = curr; curr = curr->next; delete t; }
        head = tail = nullptr; size = 0;
        curr = other.head;
        while (curr) { addStop(curr->stop); curr = curr->next; }
        return *this;
    }

    ~DoublyLinkedList() {
        DLLNode* curr = head;
        while (curr) {
            DLLNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

    void addStop(BusStop s) {
        DLLNode* newNode = new DLLNode(s);
        if (!tail) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        size++;
    }

    // View route forward: start → end
    void displayForward() const {
        if (!head) { cout << "  (empty route)" << endl; return; }
        cout << "  Forward: ";
        DLLNode* curr = head;
        while (curr) {
            cout << curr->stop.name;
            if (curr->next) cout << " → ";
            curr = curr->next;
        }
        cout << endl;
    }

    // View route backward: end → start (return journey)
    void displayBackward() const {
        if (!tail) { cout << "  (empty route)" << endl; return; }
        cout << "  Reverse: ";
        DLLNode* curr = tail;
        while (curr) {
            cout << curr->stop.name;
            if (curr->prev) cout << " → ";
            curr = curr->prev;
        }
        cout << endl;
    }

    int getSize() const { return size; }
};
