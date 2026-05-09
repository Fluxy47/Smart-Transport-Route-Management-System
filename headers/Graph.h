#pragma once
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <unordered_map>
#include <algorithm>
#include "BusStop.h"
using namespace std;

class Graph {
private:
    // stopId → BusStop info
    unordered_map<int, BusStop> stops;

    // Adjacency list: stopId → list of neighboring stopIds
    unordered_map<int, vector<int>> adjList;

    int stopCount;

public:
    Graph() : stopCount(0) {}

    // Add a stop (vertex) to the graph
    void addStop(BusStop s) {
        if (stops.find(s.id) == stops.end()) {
            stops[s.id] = s;
            adjList[s.id] = {};
            stopCount++;
        }
    }

    // Add a bidirectional connection (edge) between two stops
    void addConnection(int fromId, int toId) {
        if (stops.count(fromId) && stops.count(toId)) {
            adjList[fromId].push_back(toId);
            adjList[toId].push_back(fromId);
        } else {
            cout << "  One or both stops not found." << endl;
        }
    }

    // BFS: find shortest path (fewest stops) between two stops
    void bfsShortestPath(int startId, int endId) const {
        if (!stops.count(startId) || !stops.count(endId)) {
            cout << "  Invalid stop IDs." << endl;
            return;
        }
        if (startId == endId) {
            cout << "  Already at destination." << endl;
            return;
        }

        unordered_map<int, int>  parent;   // to reconstruct path
        unordered_map<int, bool> visited;
        queue<int> q;

        visited[startId] = true;
        parent[startId]  = -1;
        q.push(startId);

        bool found = false;

        while (!q.empty()) {
            int curr = q.front(); q.pop();

            if (curr == endId) { found = true; break; }

            for (int neighbor : adjList.at(curr)) {
                if (!visited[neighbor]) {
                    visited[neighbor]  = true;
                    parent[neighbor]   = curr;
                    q.push(neighbor);
                }
            }
        }

        if (!found) {
            cout << "  No path found between those stops." << endl;
            return;
        }

        // Reconstruct path using parent map
        vector<int> path;
        int curr = endId;
        while (curr != -1) {
            path.push_back(curr);
            curr = parent[curr];
        }
        reverse(path.begin(), path.end());

        cout << "  Shortest Path (" << path.size() - 1 << " hop(s)):" << endl;
        cout << "  ";
        for (int i = 0; i < (int)path.size(); i++) {
            cout << stops.at(path[i]).name;
            if (i < (int)path.size() - 1) cout << " → ";
        }
        cout << endl;
    }

    // DFS: check if entire network is connected
    void dfsConnectivityCheck() const {
        if (stops.empty()) {
            cout << "  No stops in network." << endl;
            return;
        }

        unordered_map<int, bool> visited;
        stack<int> stk;

        int startId = stops.begin()->first;
        stk.push(startId);

        while (!stk.empty()) {
            int curr = stk.top(); stk.pop();
            if (visited[curr]) continue;
            visited[curr] = true;
            for (int neighbor : adjList.at(curr))
                if (!visited[neighbor]) stk.push(neighbor);
        }

        if ((int)visited.size() == stopCount)
            cout << "  Network is FULLY CONNECTED. All stops are reachable." << endl;
        else
            cout << "  Network has ISOLATED stops. "
                 << stopCount - visited.size() << " stop(s) unreachable." << endl;
    }

    void displayNetwork() const {
        if (stops.empty()) { cout << "  No stops in network." << endl; return; }
        cout << "  City Network:" << endl;
        for (auto& [id, stop] : stops) {
            cout << "    " << stop.name << " → ";
            for (int nb : adjList.at(id))
                cout << stops.at(nb).name << "  ";
            cout << endl;
        }
    }

    bool stopExists(int id) const { return stops.count(id) > 0; }
    int  getStopCount() const { return stopCount; }
    BusStop getStop(int id) const { return stops.at(id); }
};
