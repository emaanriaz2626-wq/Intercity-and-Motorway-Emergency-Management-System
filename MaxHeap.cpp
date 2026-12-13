
#include "MaxHeap.h"
#include <iostream>
using namespace std;

MaxHeap::MaxHeap(int initialCapacity) {
    if (initialCapacity < 1) initialCapacity = 1;
    capacity = initialCapacity;
    count = 0;
    arr = new HeapItem[capacity];
}

MaxHeap::~MaxHeap() {
    delete[] arr;
}

bool MaxHeap::higherPriority(const HeapItem& a, const HeapItem& b) const {
    if (a.severity != b.severity) return a.severity > b.severity;
    return a.id < b.id;   // same severity: earlier incident first
}

void MaxHeap::grow() {
    int newCapacity = capacity * 2;
    HeapItem* bigger = new HeapItem[newCapacity];
    for (int i = 0; i < count; i++) bigger[i] = arr[i];
    delete[] arr;
    arr = bigger;
    capacity = newCapacity;
}

// Move the item up while it is more urgent than its parent.
void MaxHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (higherPriority(arr[index], arr[parent])) {
            HeapItem temp = arr[index];
            arr[index] = arr[parent];
            arr[parent] = temp;
            index = parent;
        } else {
            break;
        }
    }
}

// Move the item down while one of its children is more urgent.
void MaxHeap::heapifyDown(int index) {
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;

        if (left < count && higherPriority(arr[left], arr[largest])) largest = left;
        if (right < count && higherPriority(arr[right], arr[largest])) largest = right;
        if (largest == index) break;

        HeapItem temp = arr[index];
        arr[index] = arr[largest];
        arr[largest] = temp;
        index = largest;
    }
}

void MaxHeap::insert(int severity, int id) {
    if (count == capacity) grow();
    arr[count].severity = severity;
    arr[count].id = id;
    heapifyUp(count);
    count++;
}

bool MaxHeap::extractMax(HeapItem& out) {
    if (count == 0) return false;
    out = arr[0];
    arr[0] = arr[count - 1];   // move last item to the root
    count--;
    heapifyDown(0);
    return true;
}

bool MaxHeap::peek(HeapItem& out) const {
    if (count == 0) return false;
    out = arr[0];
    return true;
}

bool MaxHeap::isEmpty() const { return count == 0; }
int MaxHeap::size() const { return count; }

void MaxHeap::displayArray() const {
    if (count == 0) {
        cout << "  (heap is empty)" << endl;
        return;
    }
    cout << "  Heap array [index: ID/severity]:" << endl << "  ";
    for (int i = 0; i < count; i++)
        cout << "[" << i << ": " << arr[i].id << "/S" << arr[i].severity << "] ";
    cout << endl;
}

void MaxHeap::clear() { count = 0; }
