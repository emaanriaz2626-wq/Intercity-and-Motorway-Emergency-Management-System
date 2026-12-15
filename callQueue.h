#ifndef CALLQUEUE_H
#define CALLQUEUE_H

#include "Incident.h"

struct QueueNode {
    EmergencyCall call;
    QueueNode* next;
};

class CallQueue {
private:
    QueueNode* front;
    QueueNode* rear;
    int count;

public:
    CallQueue();
    ~CallQueue();

    void enqueue(const EmergencyCall& call);  
    bool dequeue(EmergencyCall& out);         
    bool peek(EmergencyCall& out) const;
    bool isEmpty() const;
    int size() const;
    QueueNode* getFront() const;               
    void clear();
};

#endif