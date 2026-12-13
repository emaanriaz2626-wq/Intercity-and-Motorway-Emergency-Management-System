
#ifndef SORTING_H
#define SORTING_H

#include "Incident.h"

const int SORT_BY_ID = 1;         // ascending ID
const int SORT_BY_SEVERITY = 2;   // most severe first

// Sorts arr[low..high]. Average O(n log n), worst O(n^2).
void quickSort(Incident* arr[], int low, int high, int sortKey);

// arr must already be sorted by ID. Returns index or -1. O(log n).
int binarySearchById(Incident* arr[], int n, int id);

#endif
