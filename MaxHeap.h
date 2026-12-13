
#ifndef MAXHEAP_H
#define MAXHEAP_H

struct HeapItem {
    int severity;
    int id;
};

class MaxHeap {
private:
    HeapItem* arr;
    int capacity;
    int count;

    bool higherPriority(const HeapItem& a, const HeapItem& b) const;
    void heapifyUp(int index);
    void heapifyDown(int index);
    void grow();

    // copying is not needed, so we block it
    MaxHeap(const MaxHeap&);
    MaxHeap& operator=(const MaxHeap&);

public:
    MaxHeap(int initialCapacity = 16);
    ~MaxHeap();

    void insert(int severity, int id);    // O(log n)
    bool extractMax(HeapItem& out);       // O(log n)
    bool peek(HeapItem& out) const;       // O(1)
    bool isEmpty() const;
    int size() const;
    void displayArray() const;            // shows the raw heap array
    void clear();
};

#endif
