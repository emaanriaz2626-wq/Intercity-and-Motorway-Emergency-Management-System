#include "UndoStack.h"
using namespace std;
UndoStack::UndoStack() {
    top = -1;}

void UndoStack::push(const Action& a) {
    if (top == UNDO_CAPACITY - 1) {
        // Stack is full so forget the oldest action (bottom) to make room.
        for (int i = 0; i < top; i++)
            items[i] = items[i + 1];
        top--;
    }
    top++;
    items[top] = a;
}

bool UndoStack::pop(Action& out) {
    if (top == -1) return false;   // nothing to undo
    out = items[top];
    top--;
    return true;
}

bool UndoStack::isEmpty() const { return top == -1; }
int UndoStack::size() const { return top + 1; }
void UndoStack::clear() { top = -1; }
