#pragma once
#include <iostream>
#include "Route.h"
using namespace std;

struct BSTNode {
    Route route;
    BSTNode* left;
    BSTNode* right;
    BSTNode(Route r) : route(r), left(nullptr), right(nullptr) {}
};

class BST {
private:
    BSTNode* root;

    BSTNode* insert(BSTNode* node, Route r) {
        if (!node) return new BSTNode(r);
        if (r.id < node->route.id)
            node->left  = insert(node->left,  r);
        else if (r.id > node->route.id)
            node->right = insert(node->right, r);
        return node;  // duplicate id: ignore
    }

    BSTNode* search(BSTNode* node, int id) const {
        if (!node || node->route.id == id) return node;
        if (id < node->route.id) return search(node->left,  id);
        else                     return search(node->right, id);
    }

    // Find minimum node (used in delete)
    BSTNode* findMin(BSTNode* node) {
        while (node->left) node = node->left;
        return node;
    }

    BSTNode* deleteNode(BSTNode* node, int id) {
        if (!node) return nullptr;
        if (id < node->route.id) {
            node->left  = deleteNode(node->left,  id);
        } else if (id > node->route.id) {
            node->right = deleteNode(node->right, id);
        } else {
            // Node found
            if (!node->left) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            // Two children: replace with in-order successor
            BSTNode* succ = findMin(node->right);
            node->route = succ->route;
            node->right = deleteNode(node->right, succ->route.id);
        }
        return node;
    }

    // In-order gives sorted route list by ID
    void inOrder(BSTNode* node) const {
        if (!node) return;
        inOrder(node->left);
        node->route.displayInfo();
        inOrder(node->right);
    }

    void destroy(BSTNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    void insertRoute(Route r)   { root = insert(root, r); }
    void deleteRoute(int id)    { root = deleteNode(root, id); }

    Route* searchRoute(int id) {
        BSTNode* node = search(root, id);
        if (node) return &node->route;
        return nullptr;
    }

    bool exists(int id) const { return search(root, id) != nullptr; }

    void displayAll() const {
        if (!root) { cout << "  No routes registered." << endl; return; }
        inOrder(root);
    }
};
