#pragma once
#include <iostream>
#include <vector>
#include "Route.h"
using namespace std;

// ── Merge Sort ─────────────────────────────────────────────────────────────

void merge(vector<Route>& routes, int left, int mid, int right) {
    vector<Route> L(routes.begin() + left,  routes.begin() + mid + 1);
    vector<Route> R(routes.begin() + mid + 1, routes.begin() + right + 1);

    int i = 0, j = 0, k = left;
    while (i < (int)L.size() && j < (int)R.size()) {
        // Sort descending by load (busiest routes first)
        if (L[i].totalPassengerLoad >= R[j].totalPassengerLoad)
            routes[k++] = L[i++];
        else
            routes[k++] = R[j++];
    }
    while (i < (int)L.size()) routes[k++] = L[i++];
    while (j < (int)R.size()) routes[k++] = R[j++];
}

void mergeSort(vector<Route>& routes, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(routes, left,  mid);
    mergeSort(routes, mid+1, right);
    merge(routes, left, mid, right);
}

// ── Quick Sort ─────────────────────────────────────────────────────────────

int partition(vector<Route>& routes, int low, int high) {
    int pivot = routes[high].totalPassengerLoad;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (routes[j].totalPassengerLoad >= pivot) {
            i++;
            swap(routes[i], routes[j]);
        }
    }
    swap(routes[i+1], routes[high]);
    return i + 1;
}

void quickSort(vector<Route>& routes, int low, int high) {
    if (low >= high) return;
    int pi = partition(routes, low, high);
    quickSort(routes, low,    pi - 1);
    quickSort(routes, pi + 1, high);
}

// ── Helper: display sorted results ─────────────────────────────────────────

void displaySortedRoutes(vector<Route>& routes) {
    cout << "  Routes sorted by passenger load (highest first):" << endl;
    for (auto& r : routes) {
        cout << "    Route #" << r.id << " — " << r.name
             << "  [Load: " << r.totalPassengerLoad << "]" << endl;
    }
}
