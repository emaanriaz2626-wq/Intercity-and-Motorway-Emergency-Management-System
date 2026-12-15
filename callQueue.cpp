#include "CallQueue.h"
using namespace std;

CallQueue::CallQueue() {
    front = nullptr;
    rear = nullptr;
    count = 0;}
CallQueue::~CallQueue() {
    clear();
}
void CallQueue::enqueue(const EmergencyCall& call) {
    QueueNode* node = new QueueNode;
    node->call = call;
    node->next = nullptr;

    if (rear == nullptr) {     // queue was empty
        front = node;
        rear = node;
    } else {
        rear->next = node;
        rear = node;
    }
    count++;}
bool CallQueue::dequeue(EmergencyCall& out) {
    if (front == nullptr) return false;   // underflow

    QueueNode* temp = front;
    out = temp->call;
    front = front->next;
    if (front == nullptr) rear = nullptr; // queue became empty

    delete temp;
    count--;
    return true;}
bool CallQueue::peek(EmergencyCall& out) const {
    if (front == nullptr) return false;
    out = front->call;
    return true;}
bool CallQueue::isEmpty() const { return front == nullptr; }
int CallQueue::size() const { return count; }
QueueNode* CallQueue::getFront() const { return front; }

void CallQueue::clear() {
    EmergencyCall dummy;
    while (dequeue(dummy)) { }
}
