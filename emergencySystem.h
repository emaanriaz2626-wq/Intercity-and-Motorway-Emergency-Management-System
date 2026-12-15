#ifndef EMERGENCYSYSTEM_H
#define EMERGENCYSYSTEM_H

#include <string>
#include "IncidentList.h"
#include "CallQueue.h"
#include "UndoStack.h"
#include "AVLTree.h"
#include "MaxHeap.h"
#include "Graph.h"
#include "Login.h"

class EmergencySystem {
private:
    IncidentList incidents;   // all records       
    CallQueue calls;          // waiting calls     
    UndoStack undoStack;      // undo history      
    AVLTree index;            // ID lookup        
    Graph roadMap;            // cities + roads   
    MaxHeap dispatchQueue;    // severity order    
    LoginSystem login;

    int nextId;
    std::string currentUser;
    std::string currentRole;

    // setup and saving
    void buildDefaultMap();
    void loadAll();
    void saveAll();

    // internal operations used by several menu options
    void addIncidentRecord(const Incident& inc);
    void removeIncidentRecord(int id);
    void rebuildDispatchQueue();
    void printTableHeader() const;
    void printIncidentRow(const Incident& inc) const;
    void printIncidentDetails(const Incident& inc) const;
    int chooseLocation(const std::string& prompt) const;

    // menu options
    void receiveCall();             // queue
    void processNextCall();         // queue->list + AVL + heap
    void viewWaitingCalls() const;  // queue
    void dispatchMostSevere();      // heap + Dijkstra
    void searchById() const;        // AVL
    void resolveIncident();
    void deleteIncident();
    void viewAllIncidents() const;  // linked list
    void sortAndSearchMenu() const; // quick sort + binary search
    void roadNetworkMenu() const;   // graph + Dijkstra
    void showStructures() const;    // AVL drawing + heap
    void undoLastAction();          // stack
    void addOperator();

public:
    EmergencySystem();
    void run();
};

#endif
