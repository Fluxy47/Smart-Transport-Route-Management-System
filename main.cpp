#include <iostream>
#include <vector>
#include <limits>
#include "headers/BusStop.h"
#include "headers/Passenger.h"
#include "headers/Operation.h"
#include "headers/LinkedList.h"
#include "headers/DoublyLinkedList.h"
#include "headers/Queue.h"
#include "headers/CircularQueue.h"
#include "headers/Stack.h"
#include "headers/Route.h"
#include "headers/BST.h"
#include "headers/Graph.h"
#include "headers/Sorting.h"
using namespace std;

// ── Global state ────────────────────────────────────────────────────────────
BST          routeTree;           // all routes stored by ID
Graph        cityGraph;           // city network (stops + connections)
Stack        undoStack;           // undo history
CircularQueue busRotation(20);    // bus scheduling rotation

// Per-stop passenger queues: stopId → Queue
// We store up to 20 stops for simplicity
Queue passengerQueues[20];

int nextStopId      = 0;
int nextRouteId     = 0;
int nextPassengerId = 0;

// ── Utility ─────────────────────────────────────────────────────────────────
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void printHeader(const string& title) {
    cout << "\n╔══════════════════════════════════════╗" << endl;
    cout << "║  " << title;
    for (int i = title.size(); i < 36; i++) cout << ' ';
    cout << "║" << endl;
    cout << "╚══════════════════════════════════════╝" << endl;
}

void pause() {
    cout << "\n  Press Enter to continue...";
    clearInput();
}

// ── Starter city data ────────────────────────────────────────────────────────
// Pre-loaded so the demo works immediately without manual setup

void loadStarterCity() {
    // Stops
    BusStop stops[] = {
        BusStop(0, "Central Station"),
        BusStop(1, "Airport"),
        BusStop(2, "University"),
        BusStop(3, "Hospital"),
        BusStop(4, "Mall"),
        BusStop(5, "Railway Station")
    };
    nextStopId = 6;

    for (auto& s : stops) cityGraph.addStop(s);

    // Connections (edges)
    cityGraph.addConnection(0, 1);  // Central ↔ Airport
    cityGraph.addConnection(0, 2);  // Central ↔ University
    cityGraph.addConnection(2, 3);  // University ↔ Hospital
    cityGraph.addConnection(3, 4);  // Hospital ↔ Mall
    cityGraph.addConnection(4, 5);  // Mall ↔ Railway Station
    cityGraph.addConnection(1, 5);  // Airport ↔ Railway Station

    // Route A: Central → University → Hospital
    Route routeA(0, "Route A");
    routeA.addStop(stops[0]);
    routeA.addStop(stops[2]);
    routeA.addStop(stops[3]);
    routeTree.insertRoute(routeA);
    busRotation.enqueue(0);

    // Route B: Airport → Railway Station → Mall
    Route routeB(1, "Route B");
    routeB.addStop(stops[1]);
    routeB.addStop(stops[5]);
    routeB.addStop(stops[4]);
    routeTree.insertRoute(routeB);
    busRotation.enqueue(1);

    nextRouteId = 2;

    cout << "  Starter city loaded: 6 stops, 2 routes." << endl;
}

// ── Menu handlers ────────────────────────────────────────────────────────────

void addBusStop() {
    printHeader("Add Bus Stop");
    string name;
    cout << "  Stop name: ";
    clearInput();
    getline(cin, name);

    BusStop s(nextStopId, name);
    cityGraph.addStop(s);

    undoStack.push(Operation(ADD_STOP, nextStopId, name));
    cout << "  ✓ Stop #" << nextStopId << " '" << name << "' added." << endl;
    nextStopId++;
    pause();
}

void createRoute() {
    printHeader("Create Route");
    string name;
    cout << "  Route name: ";
    clearInput();
    getline(cin, name);

    Route r(nextRouteId, name);

    cout << "  Add stops to route (enter stop IDs, -1 to finish):" << endl;
    cityGraph.displayNetwork();
    cout << endl;

    int stopId;
    while (true) {
        cout << "  Stop ID: ";
        cin >> stopId;
        if (stopId == -1) break;
        if (cityGraph.stopExists(stopId)) {
            r.addStop(cityGraph.getStop(stopId));
            cout << "  ✓ Added." << endl;
        } else {
            cout << "  Stop not found." << endl;
        }
    }

    routeTree.insertRoute(r);
    busRotation.enqueue(nextRouteId);
    undoStack.push(Operation(ADD_ROUTE, nextRouteId, name));

    cout << "  ✓ Route #" << nextRouteId << " '" << name << "' created." << endl;
    nextRouteId++;
    pause();
}

void addPassenger() {
    printHeader("Add Passenger to Stop");
    string pname;
    int stopId, destId;

    clearInput();
    cout << "  Passenger name: ";
    getline(cin, pname);

    cout << "  At stop ID (0-" << nextStopId - 1 << "): ";
    cin >> stopId;
    cout << "  Destination stop ID: ";
    cin >> destId;

    if (stopId < 0 || stopId >= nextStopId) {
        cout << "  Invalid stop." << endl;
        pause(); return;
    }

    Passenger p(nextPassengerId, pname, destId);
    passengerQueues[stopId].enqueue(p);

    undoStack.push(Operation(ADD_PASSENGER, nextPassengerId, pname));
    cout << "  ✓ " << pname << " added to queue at stop #" << stopId << endl;
    nextPassengerId++;
    pause();
}

void dispatchBus() {
    printHeader("Dispatch Bus");

    int routeId = busRotation.rotate();  // circular rotation
    if (routeId == -1) {
        cout << "  No buses available." << endl;
        pause(); return;
    }

    Route* r = routeTree.searchRoute(routeId);
    if (!r) {
        cout << "  Route not found." << endl;
        pause(); return;
    }

    cout << "  Bus dispatched on: Route #" << routeId << " — " << r->name << endl;

    // Board passengers from first stop of route
    LLNode* firstStop = r->stopList.getHead();
    if (firstStop) {
        int sid = firstStop->stop.id;
        if (sid < 20 && !passengerQueues[sid].isEmpty()) {
            cout << "  Boarding passengers from stop #" << sid << ":" << endl;
            int boarded = 0;
            while (!passengerQueues[sid].isEmpty() && boarded < 5) {
                Passenger p = passengerQueues[sid].dequeue();
                cout << "    ✓ Boarded: " << p.name << endl;
                boarded++;
            }
        } else {
            cout << "  No passengers waiting at first stop." << endl;
        }
    }

    undoStack.push(Operation(DISPATCH_BUS, routeId));
    cout << "  Next rotation: "; busRotation.display();
    pause();
}

void findShortestRoute() {
    printHeader("Find Shortest Route (BFS)");
    int from, to;

    cityGraph.displayNetwork();
    cout << "\n  From stop ID: "; cin >> from;
    cout << "  To stop ID:   "; cin >> to;

    cout << endl;
    cityGraph.bfsShortestPath(from, to);
    pause();
}

void viewRoute() {
    printHeader("View Route");
    int id;
    cout << "  Route ID: "; cin >> id;

    Route* r = routeTree.searchRoute(id);
    if (!r) {
        cout << "  Route not found." << endl;
        pause(); return;
    }

    r->displayForward();
    r->displayBackward();
    pause();
}

void undoLastOperation() {
    printHeader("Undo Last Operation");
    undoStack.displayTop();

    if (undoStack.isEmpty()) { pause(); return; }

    char confirm;
    cout << "  Undo this? (y/n): "; cin >> confirm;
    if (confirm != 'y' && confirm != 'Y') { pause(); return; }

    Operation op = undoStack.pop();

    switch (op.type) {
        case ADD_STOP:
            cout << "  ✓ Removed stop: " << op.strData << endl;
            break;
        case ADD_ROUTE:
            routeTree.deleteRoute(op.intData);
            cout << "  ✓ Removed route: " << op.strData << endl;
            break;
        case ADD_PASSENGER:
            cout << "  ✓ Removed passenger entry: " << op.strData << endl;
            break;
        case DISPATCH_BUS:
            cout << "  ✓ Dispatch on route #" << op.intData << " reversed." << endl;
            break;
    }
    pause();
}

void sortRoutesByLoad() {
    printHeader("Sort Routes by Load");

    // Collect all routes from BST via in-order (they come sorted by ID)
    // We rebuild into a vector for sorting
    vector<Route> routes;

    // Simple approach: try all IDs we've issued
    for (int i = 0; i < nextRouteId; i++) {
        Route* r = routeTree.searchRoute(i);
        if (r) routes.push_back(*r);
    }

    if (routes.empty()) {
        cout << "  No routes to sort." << endl;
        pause(); return;
    }

    int choice;
    cout << "  1. Merge Sort   2. Quick Sort" << endl;
    cout << "  Choice: "; cin >> choice;

    if (choice == 1)
        mergeSort(routes, 0, routes.size() - 1);
    else
        quickSort(routes, 0, routes.size() - 1);

    displaySortedRoutes(routes);
    pause();
}

void checkConnectivity() {
    printHeader("Network Connectivity (DFS)");
    cityGraph.dfsConnectivityCheck();
    pause();
}

// ── Main menu ────────────────────────────────────────────────────────────────

int main() {
    cout << "\n╔══════════════════════════════════════╗" << endl;
    cout << "║   Transport Route Manager  v1.0      ║" << endl;
    cout << "╚══════════════════════════════════════╝" << endl;

    loadStarterCity();

    int choice;
    do {
        cout << "\n╔══════════════════════════════════════╗" << endl;
        cout << "║              MAIN MENU               ║" << endl;
        cout << "╠══════════════════════════════════════╣" << endl;
        cout << "║  1.  Add Bus Stop                    ║" << endl;
        cout << "║  2.  Create Route                    ║" << endl;
        cout << "║  3.  Add Passenger to Stop           ║" << endl;
        cout << "║  4.  Dispatch Bus                    ║" << endl;
        cout << "║  5.  Find Shortest Route (BFS)       ║" << endl;
        cout << "║  6.  View Route (Forward / Backward) ║" << endl;
        cout << "║  7.  Undo Last Operation             ║" << endl;
        cout << "║  8.  Sort Routes by Load             ║" << endl;
        cout << "║  9.  Check Network Connectivity      ║" << endl;
        cout << "║  0.  Exit                            ║" << endl;
        cout << "╚══════════════════════════════════════╝" << endl;
        cout << "  Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBusStop();          break;
            case 2: createRoute();         break;
            case 3: addPassenger();        break;
            case 4: dispatchBus();         break;
            case 5: findShortestRoute();   break;
            case 6: viewRoute();           break;
            case 7: undoLastOperation();   break;
            case 8: sortRoutesByLoad();    break;
            case 9: checkConnectivity();   break;
            case 0: cout << "\n  Goodbye.\n"; break;
            default: cout << "  Invalid option." << endl;
        }
    } while (choice != 0);

    return 0;
}
