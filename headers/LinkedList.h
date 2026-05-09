#pragma once
#include <iostream>
#include "BusStop.h"
using namespace std;

// Each node holds one BusStop
struct LLNode {
    BusStop stop;
    LLNode* next;
    LLNode(BusStop s) : stop(s), next(nullptr) {}
};

class LinkedList {
private:
    LLNode* head;
    int size;

public:
    LinkedList() : head(nullptr), size(0) {}

    LinkedList(const LinkedList& other) : head(nullptr), size(0) {
        LLNode* curr = other.head;
        while (curr) { addStop(curr->stop); curr = curr->next; }
    }

    LinkedList& operator=(const LinkedList& other) {
        if (this == &other) return *this;
        LLNode* curr = head;
        while (curr) { LLNode* t = curr; curr = curr->next; delete t; }
        head = nullptr; size = 0;
        curr = other.head;
        while (curr) { addStop(curr->stop); curr = curr->next; }
        return *this;
    }

    ~LinkedList() {
        LLNode* curr = head;
        while (curr) {
            LLNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

    void addStop(BusStop s) {
        LLNode* newNode = new LLNode(s);
        if (!head) {
            head = newNode;
        } else {
            LLNode* curr = head;
            while (curr->next) curr = curr->next;
            curr->next = newNode;
        }
        size++;
    }

    bool removeStop(int stopId) {
        if (!head) return false;

        if (head->stop.id == stopId) {
            LLNode* temp = head;
            head = head->next;
            delete temp;
            size--;
            return true;
        }

        LLNode* curr = head;
        while (curr->next && curr->next->stop.id != stopId)
            curr = curr->next;

        if (curr->next) {
            LLNode* temp = curr->next;
            curr->next = temp->next;
            delete temp;
            size--;
            return true;
        }
        return false;
    }

    // Linear search through stops
    bool contains(int stopId) const {
        LLNode* curr = head;
        while (curr) {
            if (curr->stop.id == stopId) return true;
            curr = curr->next;
        }
        return false;
    }

    void display() const {
        if (!head) { cout << "  (no stops)" << endl; return; }
        LLNode* curr = head;
        while (curr) {
            cout << "  " << curr->stop.name;
            if (curr->next) cout << " → ";
            curr = curr->next;
        }
        cout << endl;
    }

    int getSize() const { return size; }
    LLNode* getHead() const { return head; }
};
