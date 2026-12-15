#ifndef UNDOSTACK_H
#define UNDOSTACK_H
#include "Incident.h"
const int ACTION_ADD    = 1;  // incident was registered
const int ACTION_DELETE = 2;  // incident was deleted
const int ACTION_STATUS = 3;  // incident's status changed
struct Action {
    int type;
    Incident before;   // copy of the incident before the action
};

const int UNDO_CAPACITY = 50;

class UndoStack {
private:
    Action items[UNDO_CAPACITY];
    int top;   // index of the top element, -1 when empty

public:
    UndoStack();
    void push(const Action& a);   // O(1)
    bool pop(Action& out);        // O(1)
    bool isEmpty() const;
    int size() const;
    void clear();
};

#endif
