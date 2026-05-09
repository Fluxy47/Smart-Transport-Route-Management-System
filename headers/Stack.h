#pragma once
#include <iostream>
#include "Operation.h"
using namespace std;

struct StackNode {
    Operation op;
    StackNode* next;
    StackNode(Operation o) : op(o), next(nullptr) {}
};

class Stack {
private:
    StackNode* top;
    int size;

public:
    Stack() : top(nullptr), size(0) {}

    ~Stack() {
        while (!isEmpty()) pop();
    }

    void push(Operation op) {
        StackNode* newNode = new StackNode(op);
        newNode->next = top;
        top = newNode;
        size++;
    }

    Operation pop() {
        if (isEmpty()) {
            cout << "Nothing to undo." << endl;
            return Operation();
        }
        StackNode* temp = top;
        Operation op = temp->op;
        top = top->next;
        delete temp;
        size--;
        return op;
    }

    Operation peek() const {
        if (isEmpty()) return Operation();
        return top->op;
    }

    bool isEmpty() const { return top == nullptr; }
    int  getSize() const { return size; }

    // Show what can be undone
    void displayTop() const {
        if (isEmpty()) { cout << "  Nothing to undo." << endl; return; }
        cout << "  Last action: " << top->op.describe() << endl;
    }
};
