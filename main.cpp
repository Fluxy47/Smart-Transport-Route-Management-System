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
#include "headers/Bus.h"
using namespace std;

//chcp 65001

// ── Global state ─────────────────────────────────────────────────────────────
BST           routeTree;           // all routes stored by ID
Graph         cityGraph;           // city network (stops + connections)
Stack         undoStack;           // undo history
CircularQueue busRotation(20);     // bus scheduling rotation

// Per-stop passenger queues: stopId → Queue
Queue passengerQueues[20];

// Active bus fleet — up to 10 buses in service simultaneously
Bus  busFleet[10];
int  activeBuses    = 0;
int  nextBusId      = 0;

int nextStopId      = 0;
int nextRouteId     = 0;
int nextPassengerId = 0;

void showStops();   // forward declaration

// ── Utility ───────────────────────────────────────────────────────────────────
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

// ── Starter city data ─────────────────────────────────────────────────────────
void loadStarterCity() {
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

    cityGraph.addConnection(0, 1);
    cityGraph.addConnection(0, 2);
    cityGraph.addConnection(2, 3);
    cityGraph.addConnection(3, 4);
    cityGraph.addConnection(4, 5);
    cityGraph.addConnection(1, 5);

    Route routeA(0, "Route A");
    routeA.addStop(stops[0]);
    routeA.addStop(stops[2]);
    routeA.addStop(stops[3]);
    routeTree.insertRoute(routeA);
    busRotation.enqueue(0);

    Route routeB(1, "Route B");
    routeB.addStop(stops[1]);
    routeB.addStop(stops[5]);
    routeB.addStop(stops[4]);
    routeTree.insertRoute(routeB);
    busRotation.enqueue(1);

    nextRouteId = 2;
    cout << "  Starter city loaded: 6 stops, 2 routes." << endl;
}

// ── Menu handlers ─────────────────────────────────────────────────────────────

void addBusStop() {
    printHeader("Add Bus Stop");
    string name;
    cout << "  Stop name: ";
    clearInput();
    getline(cin, name);

    BusStop s(nextStopId, name);
    cityGraph.addStop(s);

    undoStack.push(Operation(ADD_STOP, nextStopId, name));
    cout << "  Stop #" << nextStopId << " '" << name << "' added." << endl;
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

    cout << "  Current stops in city:" << endl;
    cityGraph.displayNetwork();
    cout << "\n  Add stop IDs to route (-1 to finish):" << endl;

    int stopId;
    while (true) {
        cout << "  Stop ID: ";
        cin >> stopId;
        if (stopId == -1) break;
        if (cityGraph.stopExists(stopId)) {
            r.addStop(cityGraph.getStop(stopId));
            cout << "  Added." << endl;
        } else {
            cout << "  Stop not found." << endl;
        }
    }

    routeTree.insertRoute(r);
    busRotation.enqueue(nextRouteId);
    undoStack.push(Operation(ADD_ROUTE, nextRouteId, name));
    cout << "  Route #" << nextRouteId << " '" << name << "' created." << endl;
    nextRouteId++;
    pause();
}

void addPassenger() {
    printHeader("Add Passenger to Stop");
    string pname;
    int stopId, destId;

    showStops();
    clearInput();
    cout << "  Passenger name: ";
    getline(cin, pname);
    cout << "  At stop ID (ID from list above): ";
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
    cout << "  " << pname << " added to queue at Stop #" << stopId << endl;
    cout << "  Passengers now waiting at Stop #" << stopId
         << ": " << passengerQueues[stopId].getSize() << endl;
    nextPassengerId++;
    pause();
}

void dispatchBus() {
    printHeader("Dispatch Bus");

    if (activeBuses >= 10) {
        cout << "  Fleet full. Max 10 buses active." << endl;
        pause(); return;
    }

    int routeId = busRotation.rotate();
    if (routeId == -1) {
        cout << "  No routes in rotation." << endl;
        pause(); return;
    }

    Route* r = routeTree.searchRoute(routeId);
    if (!r) {
        cout << "  Route not found." << endl;
        pause(); return;
    }

    // Create a new bus and assign it to this route
    Bus newBus(nextBusId, routeId, 5);
    cout << "  Bus #" << nextBusId << " dispatched on Route #"
         << routeId << " — " << r->name << endl;

    // Board passengers from the first stop on the route
    LLNode* firstStop = r->stopList.getHead();
    if (firstStop) {
        int sid = firstStop->stop.id;
        if (sid < 20 && !passengerQueues[sid].isEmpty()) {
            cout << "  Boarding at Stop #" << sid
                 << " (" << firstStop->stop.name << "):" << endl;

            int boarded = 0;
            while (!passengerQueues[sid].isEmpty() && !newBus.isFull()) {
                newBus.boardPassenger(passengerQueues[sid]);
                boarded++;
            }

            if (newBus.isFull() && !passengerQueues[sid].isEmpty())
                cout << "  Bus full. "
                     << passengerQueues[sid].getSize()
                     << " passenger(s) still waiting." << endl;
        } else {
            cout << "  No passengers waiting at first stop." << endl;
        }
    }

    // ── Drop off at second stop if route has one ──
    LLNode* secondStop = firstStop ? firstStop->next : nullptr;
    if (secondStop) {
        cout << "  Bus arrives at Stop #" << secondStop->stop.id
             << " (" << secondStop->stop.name << "):" << endl;
        newBus.dropOffPassengers(secondStop->stop.id);
    }

    // Store bus in fleet
    busFleet[activeBuses] = newBus;
    activeBuses++;
    nextBusId++;

    undoStack.push(Operation(DISPATCH_BUS, routeId));
    cout << "\n  Next rotation: "; busRotation.display();
    pause();
}

void viewBusStatus() {
    printHeader("Bus Fleet Status");

    if (activeBuses == 0) {
        cout << "  No buses currently dispatched." << endl;
        pause(); return;
    }

    for (int i = 0; i < activeBuses; i++) {
        busFleet[i].displayStatus();
        cout << endl;
    }
    pause();
}

void findShortestRoute() {
    printHeader("Find Shortest Route (BFS)");
    int from, to;
    showStops();
    cout << "  From stop ID: "; cin >> from;
    cout << "  To stop ID:   "; cin >> to;
    cout << endl;
    cityGraph.bfsShortestPath(from, to);
    pause();
}

void viewRoute() {
    printHeader("View Route (Forward / Backward)");
    int id;
    cout << "  Route ID: "; cin >> id;

    Route* r = routeTree.searchRoute(id);
    if (!r) {
        cout << "  Route not found." << endl;
        pause(); return;
    }

    cout << "  Route #" << r->id << " — " << r->name << endl;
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
            cout << "  Removed stop: " << op.strData << endl;
            break;
        case ADD_ROUTE:
            routeTree.deleteRoute(op.intData);
            cout << "  Removed route: " << op.strData << endl;
            break;
        case ADD_PASSENGER:
            cout << "  Removed passenger entry: " << op.strData << endl;
            break;
        case DISPATCH_BUS:
            if (activeBuses > 0) activeBuses--;
            cout << "  Dispatch on Route #" << op.intData << " reversed." << endl;
            break;
    }
    pause();
}

void sortRoutesByLoad() {
    printHeader("Sort Routes by Load");

    vector<Route> routes;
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

// ── Connect stops ────────────────────────────────────────────────────────────

// Helper: always show stop list before asking for an ID
void showStops() {
    cout << "  Available stops:" << endl;
    cityGraph.displayNetwork();
    cout << endl;
}

void connectStops() {
    printHeader("Connect Bus Stops");
    int a, b;

    showStops();
    cout << "  Enter first stop ID:  "; cin >> a;
    cout << "  Enter second stop ID: "; cin >> b;

    if (!cityGraph.stopExists(a) || !cityGraph.stopExists(b)) {
        cout << "  Invalid stop ID(s)." << endl;
        pause(); return;
    }

    cityGraph.addConnection(a, b);
    cout << "  Connected Stop #" << a << " <--> Stop #" << b << endl;
    undoStack.push(Operation(ADD_STOP, a, "connection"));
    pause();
}

// ── Main menu ─────────────────────────────────────────────────────────────────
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
        cout << "║  5.  View Bus Fleet Status           ║" << endl;
        cout << "║  6.  Find Shortest Route (BFS)       ║" << endl;
        cout << "║  7.  View Route (Forward / Backward) ║" << endl;
        cout << "║  8.  Undo Last Operation             ║" << endl;
        cout << "║  9.  Sort Routes by Load             ║" << endl;
        cout << "║  10. Check Network Connectivity      ║" << endl;
        cout << "║  11. Connect Bus Stops               ║" << endl;
        cout << "║  0.  Exit                            ║" << endl;
        cout << "╚══════════════════════════════════════╝" << endl;
        cout << "  Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:  addBusStop();        break;
            case 2:  createRoute();       break;
            case 3:  addPassenger();      break;
            case 4:  dispatchBus();       break;
            case 5:  viewBusStatus();     break;
            case 6:  findShortestRoute(); break;
            case 7:  viewRoute();         break;
            case 8:  undoLastOperation(); break;
            case 9:  sortRoutesByLoad();  break;
            case 10: checkConnectivity(); break;
            case 11: connectStops();    break;
            case 0:  cout << "\n  Goodbye.\n"; break;
            default: cout << "  Invalid option." << endl;
        }
    } while (choice != 0);

    return 0;
}
