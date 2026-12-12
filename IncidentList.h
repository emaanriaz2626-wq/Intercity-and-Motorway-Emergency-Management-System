// SINGLY LINKED LIST that stores every incident record.
// The AVL tree and the heap only keep pointers/IDs;the real data lives here.
#ifndef INCIDENTLIST_H
#define INCIDENTLIST_H
#include "Incident.h"
struct ListNode {
    Incident data;
    ListNode* next;
};

class IncidentList {
private:
    ListNode* head;
    ListNode* tail;   // kept so adding at the end is O(1)
    int count;

public:
    IncidentList();
    ~IncidentList();

    Incident* add(const Incident& inc);  // insert at tail, O(1)
    bool remove(int id);                 // delete by ID, O(n)
    Incident* find(int id) const;        // linear search, O(n)
    int toArray(Incident* arr[]) const;  // copy pointers into an array
    ListNode* getHead() const;
    int size() const;
    bool isEmpty() const;
    void clear();
};
#endif
