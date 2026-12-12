#include "IncidentList.h"
using namespace std;
IncidentList::IncidentList() {
    head = nullptr;
    tail = nullptr;
    count = 0;
}
IncidentList::~IncidentList() {
    clear();
}
// Add a new node at the end of the list.
Incident* IncidentList::add(const Incident& inc) {
    ListNode* node = new ListNode;
    node->data = inc;
    node->next = nullptr;

    if (head == nullptr) {      // empty list
        head = node;
        tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    count++;
    return &node->data;   // ptr used by the AVL tree
}
// Remove the node with the given ID.
bool IncidentList::remove(int id) {
    ListNode* prev = nullptr;
    ListNode* curr = head;

    while (curr != nullptr && curr->data.id != id) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) return false;   // not found

    if (prev == nullptr) head = curr->next;   // removing the first node
    else prev->next = curr->next;

    if (curr == tail) tail = prev;            // removing the last node

    delete curr;
    count--;
    return true;
}

Incident* IncidentList::find(int id) const {
    ListNode* curr = head;
    while (curr != nullptr) {
        if (curr->data.id == id) return &curr->data;
        curr = curr->next;
    }
    return nullptr;
}
int IncidentList::toArray(Incident* arr[]) const {
    int i = 0;
    ListNode* curr = head;
    while (curr != nullptr) {
        arr[i++] = &curr->data;
        curr = curr->next;
    }
    return i;
}
ListNode* IncidentList::getHead() const { return head; }
int IncidentList::size() const { return count; }
bool IncidentList::isEmpty() const { return count == 0; }

void IncidentList::clear() {
    while (head != nullptr) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
    count = 0;
}
