#pragma once
#include <string>
using namespace std;

// Every user action gets wrapped in this before going onto the undo Stack
// Type tells us what to reverse, data carries the relevant ID or name

enum OperationType {
    ADD_STOP,
    ADD_ROUTE,
    ADD_PASSENGER,
    DISPATCH_BUS
};

struct Operation {
    OperationType type;
    int intData;       // stores an ID (stop id, route id, etc.)
    string strData;    // stores a name if needed

    Operation() : type(ADD_STOP), intData(-1), strData("") {}
    Operation(OperationType t, int i, string s = "")
        : type(t), intData(i), strData(s) {}

    string describe() const {
        switch(type) {
            case ADD_STOP:      return "Added stop: " + strData;
            case ADD_ROUTE:     return "Created route: " + strData;
            case ADD_PASSENGER: return "Added passenger: " + strData;
            case DISPATCH_BUS:  return "Dispatched bus on route #" + to_string(intData);
            default:            return "Unknown operation";
        }
    }
};
