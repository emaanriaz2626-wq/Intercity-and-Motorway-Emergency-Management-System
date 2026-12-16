# Intercity and Motorway Emergency Management System

CS-214 Data Structures and Algorithms semester project, GIK Institute (Dr. Salman Ahmed).

A C++ console program for a motorway rescue control room: operators receive emergency calls,
register them as incidents, dispatch the most severe one first, and send rescue teams to the
nearest hospital by the shortest route on a map of 117 locations across Pakistan's motorways.

**Team:** Amna Aamer, Amna Faisal, Eman Riaz, Abaan Rana

## Build and run

From the project folder (the one containing `data/`):

```
g++ -std=c++11 -o main.exe *.cpp
main.exe
```

Default login: `admin` / `admin123`.

## Data structures used

| Structure / algorithm | File | Used for |
|---|---|---|
| Singly linked list | IncidentList | All incident records |
| Queue (linked list) | callQueue | Incoming calls, first come first served |
| Stack (array) | undoStack | Undo last action |
| AVL tree | AVLTree | Search / insert / delete incidents by ID in O(log n) |
| Max-heap | MaxHeap | Dispatch the most severe incident first |
| Graph + Dijkstra | Graph | Shortest route and nearest hospital |
| Quick sort | Sorting | Sort incidents by severity or ID |
| File handling | fileManager, Login | Save and load data in `data/` |

## Team split

| Member | Files |
|---|---|
| Amna Aamer | IncidentList, callQueue, undoStack, fileManager, Login, Utils, emergencySystem, main |
| Amna Faisal | AVLTree |
| Eman | Graph, data/map.txt |
| Abaan | MaxHeap, Sorting |
