
#include "Sorting.h"
using namespace std;

// true if a should come before b in the sorted order
static bool comesBefore(Incident* a, Incident* b, int sortKey) {
    if (sortKey == SORT_BY_SEVERITY) {
        if (a->severity != b->severity) return a->severity > b->severity;
        return a->id < b->id;     // tie: smaller ID first
    }
    return a->id < b->id;         // SORT_BY_ID
}

static void swapPtr(Incident*& a, Incident*& b) {
    Incident* temp = a;
    a = b;
    b = temp;
}

// Lomuto partition: last element is the pivot. Everything that
// should come before the pivot is moved to its left.
static int partition(Incident* arr[], int low, int high, int sortKey) {
    Incident* pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (comesBefore(arr[j], pivot, sortKey)) {
            i++;
            swapPtr(arr[i], arr[j]);
        }
    }
    swapPtr(arr[i + 1], arr[high]);
    return i + 1;   // final position of the pivot
}

void quickSort(Incident* arr[], int low, int high, int sortKey) {
    if (low < high) {
        int p = partition(arr, low, high, sortKey);
        quickSort(arr, low, p - 1, sortKey);
        quickSort(arr, p + 1, high, sortKey);
    }
}

int binarySearchById(Incident* arr[], int n, int id) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid]->id == id) return mid;
        if (arr[mid]->id < id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}
