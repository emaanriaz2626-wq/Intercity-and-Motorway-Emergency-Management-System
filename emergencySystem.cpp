
#include "EmergencySystem.h"
#include "FileManager.h"
#include "Sorting.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
using namespace std;

const string INCIDENTS_FILE = "data/incidents.txt";
const string CALLS_FILE     = "data/calls.txt";
const string MAP_FILE       = "data/map.txt";
const string USERS_FILE     = "data/users.txt";

const int MAX_INCIDENTS = 1000;   // size of temporary arrays for sorting

const int NUM_TYPES = 6;
const string INCIDENT_TYPES[NUM_TYPES] = {
    "Road Accident", "Fire", "Medical Emergency",
    "Vehicle Breakdown", "Crime", "Natural Disaster"
};

EmergencySystem::EmergencySystem() : login(USERS_FILE) {
    nextId = 1001;
}

// Approximate motorway/road distances (km) between real cities.
void EmergencySystem::buildDefaultMap() {
    roadMap.clear();
    int peshawar   = roadMap.addLocation("Peshawar", true, "Lady Reading Hospital");
    int mardan     = roadMap.addLocation("Mardan", true, "Mardan Medical Complex");
    int swabi      = roadMap.addLocation("Swabi Interchange", false, "");
    int topi       = roadMap.addLocation("Topi", true, "GIKI Medical Centre");
    int islamabad  = roadMap.addLocation("Islamabad", true, "PIMS Hospital");
    int rawalpindi = roadMap.addLocation("Rawalpindi", true, "Holy Family Hospital");
    int abbottabad = roadMap.addLocation("Abbottabad", true, "Ayub Teaching Hospital");
    int chakri     = roadMap.addLocation("Chakri Interchange", false, "");
    int kallar     = roadMap.addLocation("Kallar Kahar", false, "");
    int bhera      = roadMap.addLocation("Bhera Interchange", false, "");
    int sargodha   = roadMap.addLocation("Sargodha", true, "DHQ Hospital Sargodha");
    int pindiB     = roadMap.addLocation("Pindi Bhattian", false, "");
    int faisalabad = roadMap.addLocation("Faisalabad", true, "Allied Hospital");
    int lahore     = roadMap.addLocation("Lahore", true, "Mayo Hospital");
    int gujranwala = roadMap.addLocation("Gujranwala", true, "DHQ Hospital Gujranwala");
    int sialkot    = roadMap.addLocation("Sialkot", false, "");
    int multan     = roadMap.addLocation("Multan", true, "Nishtar Hospital");

    roadMap.addRoad(peshawar, mardan, 60);
    roadMap.addRoad(peshawar, swabi, 75);
    roadMap.addRoad(mardan, swabi, 35);
    roadMap.addRoad(swabi, topi, 20);
    roadMap.addRoad(swabi, islamabad, 85);
    roadMap.addRoad(islamabad, rawalpindi, 15);
    roadMap.addRoad(islamabad, abbottabad, 120);
    roadMap.addRoad(islamabad, chakri, 40);
    roadMap.addRoad(rawalpindi, chakri, 30);
    roadMap.addRoad(chakri, kallar, 70);
    roadMap.addRoad(kallar, bhera, 60);
    roadMap.addRoad(bhera, sargodha, 45);
    roadMap.addRoad(bhera, pindiB, 75);
    roadMap.addRoad(pindiB, faisalabad, 75);
    roadMap.addRoad(pindiB, lahore, 100);
    roadMap.addRoad(faisalabad, multan, 240);
    roadMap.addRoad(lahore, multan, 340);
    roadMap.addRoad(lahore, gujranwala, 70);
    roadMap.addRoad(gujranwala, sialkot, 55);
    roadMap.addRoad(lahore, sialkot, 125);
    roadMap.addRoad(rawalpindi, gujranwala, 220);
}

void EmergencySystem::loadAll() {
    if (!FileManager::loadMap(roadMap, MAP_FILE)) {
        buildDefaultMap();
        FileManager::saveMap(roadMap, MAP_FILE);
        cout << "Map file not found. Created default map in " << MAP_FILE << endl;
    }

    int n = FileManager::loadIncidents(incidents, INCIDENTS_FILE);

    // Build the AVL index and find the next free ID.
    index.setShowRotations(false);   // stay quiet while loading
    for (ListNode* node = incidents.getHead(); node != nullptr; node = node->next) {
        index.insert(node->data.id, &node->data);
        if (node->data.id >= nextId) nextId = node->data.id + 1;
    }
    index.setShowRotations(true);

    rebuildDispatchQueue();
    int c = FileManager::loadCalls(calls, CALLS_FILE);
    login.load();

    cout << "Loaded " << roadMap.getCount() << " locations, " << n
         << " incidents and " << c << " waiting calls." << endl;
}

void EmergencySystem::saveAll() {
    bool ok = FileManager::saveIncidents(incidents, INCIDENTS_FILE)
           && FileManager::saveCalls(calls, CALLS_FILE)
           && login.save();
    if (ok) cout << "  All data saved to the data/ folder." << endl;
    else    cout << "  ERROR: could not save. Does the data/ folder exist?" << endl;
}


// Every incident lives in the list, and is indexed in the AVL tree.
// Pending incidents also go into the dispatch heap.
void EmergencySystem::addIncidentRecord(const Incident& inc) {
    Incident* stored = incidents.add(inc);
    index.insert(stored->id, stored);
    if (stored->status == STATUS_PENDING)
        dispatchQueue.insert(stored->severity, stored->id);
}

void EmergencySystem::removeIncidentRecord(int id) {
    index.remove(id);       // remove from the tree first (it points into the list)
    incidents.remove(id);
    rebuildDispatchQueue();
}

// Heap holds only pending incidents; rebuilt after delete/undo.
void EmergencySystem::rebuildDispatchQueue() {
    dispatchQueue.clear();
    for (ListNode* n = incidents.getHead(); n != nullptr; n = n->next)
        if (n->data.status == STATUS_PENDING)
            dispatchQueue.insert(n->data.severity, n->data.id);
}

void EmergencySystem::printTableHeader() const {
    cout << "  " << left << setw(6) << "ID" << setw(18) << "Caller"
         << setw(19) << "Type" << setw(20) << "Location"
         << setw(5) << "Sev" << "Status" << endl;
    cout << "  " << string(76, '-') << endl;
}

void EmergencySystem::printIncidentRow(const Incident& inc) const {
    cout << "  " << left << setw(6) << inc.id << setw(18) << inc.callerName.substr(0, 17)
         << setw(19) << inc.type << setw(20) << roadMap.getName(inc.location).substr(0, 19)
         << setw(5) << inc.severity << statusToString(inc.status) << right << endl;
}

void EmergencySystem::printIncidentDetails(const Incident& inc) const {
    cout << "  ID       : " << inc.id << endl;
    cout << "  Caller   : " << inc.callerName << endl;
    cout << "  Type     : " << inc.type << endl;
    cout << "  Location : " << roadMap.getName(inc.location) << endl;
    cout << "  Severity : " << inc.severity << " / 5" << endl;
    cout << "  Status   : " << statusToString(inc.status) << endl;
}

int EmergencySystem::chooseLocation(const string& prompt) const {
    roadMap.listLocations();
    return readInt(prompt, 0, roadMap.getCount() - 1);
}

void EmergencySystem::receiveCall() {
    cout << "\n--- RECEIVE EMERGENCY CALL ---" << endl;
    EmergencyCall c;
    c.callerName = readText("Caller name: ");
    for (int i = 0; i < NUM_TYPES; i++)
        cout << "  " << i + 1 << ". " << INCIDENT_TYPES[i] << endl;
    c.type = INCIDENT_TYPES[readInt("Emergency type: ", 1, NUM_TYPES) - 1];
    c.location = chooseLocation("Location number: ");
    cout << "  Severity: 1 = minor, 3 = serious, 5 = life threatening" << endl;
    c.severity = readInt("Severity (1-5): ", 1, 5);

    calls.enqueue(c);
    cout << "  Call added to the queue. Calls waiting: " << calls.size() << endl;
}

void EmergencySystem::processNextCall() {
    EmergencyCall c;
    if (!calls.dequeue(c)) {
        cout << "  No calls waiting in the queue." << endl;
        return;
    }
    Incident inc;
    inc.id = nextId++;
    inc.callerName = c.callerName;
    inc.type = c.type;
    inc.location = c.location;
    inc.severity = c.severity;
    inc.status = STATUS_PENDING;

    addIncidentRecord(inc);

    Action a;
    a.type = ACTION_ADD;
    a.before = inc;
    undoStack.push(a);

    cout << "  Call processed. Incident registered:" << endl;
    printIncidentDetails(inc);
    cout << "  Calls still waiting: " << calls.size() << endl;
}

void EmergencySystem::viewWaitingCalls() const {
    cout << "\n--- WAITING CALLS (front of queue first) ---" << endl;
    if (calls.isEmpty()) {
        cout << "  No calls waiting." << endl;
        return;
    }
    int pos = 1;
    for (QueueNode* n = calls.getFront(); n != nullptr; n = n->next) {
        cout << "  " << pos++ << ". " << n->call.callerName << " | " << n->call.type
             << " | " << roadMap.getName(n->call.location)
             << " | severity " << n->call.severity << endl;
    }
}

void EmergencySystem::dispatchMostSevere() {
    cout << "\n--- DISPATCH MOST SEVERE INCIDENT ---" << endl;
    HeapItem top;
    while (dispatchQueue.extractMax(top)) {
        Incident* inc = index.search(top.id);
        // skip anything that is no longer pending (safety check)
        if (inc == nullptr || inc->status != STATUS_PENDING) continue;

        Incident before = *inc;
        inc->status = STATUS_DISPATCHED;

        Action a;
        a.type = ACTION_STATUS;
        a.before = before;
        undoStack.push(a);

        cout << "  Highest priority incident:" << endl;
        printIncidentDetails(*inc);
        cout << endl;
        roadMap.showRouteToNearestHospital(inc->location);
        cout << "  Rescue team dispatched. Pending incidents left: "
             << dispatchQueue.size() << endl;
        return;
    }
    cout << "  No pending incidents to dispatch." << endl;
}

// ============================================================
// Search by ID with the AVL tree   (Member 2)
// ============================================================

void EmergencySystem::searchById() const {
    int id = readInt("Enter incident ID: ", 0, 999999999);
    Incident* inc = index.search(id);
    if (inc == nullptr) {
        cout << "  No incident with ID " << id << "." << endl;
        return;
    }
    cout << "  Found in AVL tree (height " << index.getHeight() << ", "
         << index.size() << " nodes):" << endl;
    printIncidentDetails(*inc);
}


void EmergencySystem::resolveIncident() {
    int id = readInt("Enter incident ID to mark resolved: ", 0, 999999999);
    Incident* inc = index.search(id);
    if (inc == nullptr) {
        cout << "  No incident with ID " << id << "." << endl;
        return;
    }
    if (inc->status == STATUS_RESOLVED) {
        cout << "  Incident is already resolved." << endl;
        return;
    }
    Action a;
    a.type = ACTION_STATUS;
    a.before = *inc;
    undoStack.push(a);

    bool wasPending = (inc->status == STATUS_PENDING);
    inc->status = STATUS_RESOLVED;
    if (wasPending) rebuildDispatchQueue();   // take it out of the heap
    cout << "  Incident " << id << " marked as resolved." << endl;
}

void EmergencySystem::deleteIncident() {
    int id = readInt("Enter incident ID to delete: ", 0, 999999999);
    Incident* inc = index.search(id);
    if (inc == nullptr) {
        cout << "  No incident with ID " << id << "." << endl;
        return;
    }
    Action a;
    a.type = ACTION_DELETE;
    a.before = *inc;          // keep a copy so it can be restored
    undoStack.push(a);

    removeIncidentRecord(id);
    cout << "  Incident " << id << " deleted." << endl;
}

void EmergencySystem::viewAllIncidents() const {
    cout << "\n--- ALL INCIDENTS (linked list order) ---" << endl;
    if (incidents.isEmpty()) {
        cout << "  No incidents recorded." << endl;
        return;
    }
    printTableHeader();
    int pending = 0, dispatched = 0, resolved = 0;
    for (ListNode* n = incidents.getHead(); n != nullptr; n = n->next) {
        printIncidentRow(n->data);
        if (n->data.status == STATUS_PENDING) pending++;
        else if (n->data.status == STATUS_DISPATCHED) dispatched++;
        else resolved++;
    }
    cout << "  Total: " << incidents.size() << "  (Pending " << pending
         << ", Dispatched " << dispatched << ", Resolved " << resolved << ")" << endl;
}

void EmergencySystem::sortAndSearchMenu() const {
    if (incidents.isEmpty()) {
        cout << "  No incidents recorded." << endl;
        return;
    }
    cout << "\n--- SORT AND SEARCH ---" << endl;
    cout << "  1. Sort by severity (quick sort)" << endl;
    cout << "  2. Sort by ID (quick sort)" << endl;
    cout << "  3. Binary search by ID" << endl;
    cout << "  0. Back" << endl;
    int choice = readInt("Choice: ", 0, 3);
    if (choice == 0) return;

    // copy pointers from the list into an array, so the list itself
    // keeps its original order
    Incident** arr = new Incident*[incidents.size()];
    int n = incidents.toArray(arr);

    if (choice == 1 || choice == 2) {
        quickSort(arr, 0, n - 1, choice == 1 ? SORT_BY_SEVERITY : SORT_BY_ID);
        printTableHeader();
        for (int i = 0; i < n; i++) printIncidentRow(*arr[i]);
    } else {
        int id = readInt("Enter incident ID: ", 0, 999999999);
        quickSort(arr, 0, n - 1, SORT_BY_ID);   // binary search needs sorted data
        int pos = binarySearchById(arr, n, id);
        if (pos == -1) {
            cout << "  ID " << id << " not found." << endl;
        } else {
            cout << "  Found at index " << pos << " of the sorted array:" << endl;
            printIncidentDetails(*arr[pos]);
        }
    }
    delete[] arr;
}

void EmergencySystem::roadNetworkMenu() const {
    while (true) {
        cout << "\n--- ROAD NETWORK ---" << endl;
        cout << "  1. Show road network" << endl;
        cout << "  2. Shortest route between two locations (Dijkstra)" << endl;
        cout << "  3. Nearest hospital from a location (Dijkstra)" << endl;
        cout << "  4. List hospitals" << endl;
        cout << "  0. Back" << endl;
        int choice = readInt("Choice: ", 0, 4);
        if (choice == 0) return;

        if (choice == 1) {
            roadMap.displayNetwork();
        } else if (choice == 2) {
            int a = chooseLocation("From (number): ");
            int b = readInt("To (number): ", 0, roadMap.getCount() - 1);
            roadMap.showShortestRoute(a, b);
        } else if (choice == 3) {
            int a = chooseLocation("Location (number): ");
            roadMap.showRouteToNearestHospital(a);
        } else {
            roadMap.listHospitals();
        }
    }
}


void EmergencySystem::showStructures() const {
    cout << "\n--- AVL TREE (sideways: root on the left, right child above) ---" << endl;
    index.printTree();
    cout << "  Nodes: " << index.size() << ", height: " << index.getHeight() << endl;

    cout << "\n--- DISPATCH MAX-HEAP ---" << endl;
    dispatchQueue.displayArray();
    HeapItem top;
    if (dispatchQueue.peek(top))
        cout << "  Next to dispatch: incident " << top.id
             << " (severity " << top.severity << ")" << endl;

    cout << "\n  Undo stack holds " << undoStack.size() << " action(s)." << endl;
}

void EmergencySystem::undoLastAction() {
    Action a;
    if (!undoStack.pop(a)) {
        cout << "  Nothing to undo." << endl;
        return;
    }
    if (a.type == ACTION_ADD) {
        // remove the incident and put its call back in the queue
        removeIncidentRecord(a.before.id);
        EmergencyCall c;
        c.callerName = a.before.callerName;
        c.type = a.before.type;
        c.location = a.before.location;
        c.severity = a.before.severity;
        calls.enqueue(c);
        cout << "  Undone: incident " << a.before.id
             << " removed and its call returned to the queue." << endl;
    } else if (a.type == ACTION_DELETE) {
        addIncidentRecord(a.before);
        cout << "  Undone: incident " << a.before.id << " restored." << endl;
    } else if (a.type == ACTION_STATUS) {
        Incident* inc = index.search(a.before.id);
        if (inc != nullptr) {
            inc->status = a.before.status;
            rebuildDispatchQueue();
            cout << "  Undone: incident " << a.before.id << " is "
                 << statusToString(inc->status) << " again." << endl;
        }
    }
}

void EmergencySystem::addOperator() {
    if (currentRole != "admin") {
        cout << "  Only an admin can add users." << endl;
        return;
    }
    string u = readText("New username: ");
    string p = readText("New password: ");
    if (login.addUser(u, p, "operator")) {
        login.save();
        cout << "  Operator '" << u << "' added." << endl;
    } else {
        cout << "  Could not add user (name taken or user list full)." << endl;
    }
}


void EmergencySystem::run() {
    cout << "==========================================================" << endl;
    cout << "   INTERCITY AND MOTORWAY EMERGENCY MANAGEMENT SYSTEM" << endl;
    cout << "==========================================================" << endl;
    loadAll();

    if (!login.login(currentUser, currentRole)) return;

    while (true) {
        cout << "\n==================== MAIN MENU ====================" << endl;
        cout << "  Calls waiting: " << calls.size()
             << "   |   Pending incidents: " << dispatchQueue.size() << endl;
        cout << "  1. Receive emergency call" << endl;
        cout << "  2. Process next call (register incident)" << endl;
        cout << "  3. View waiting calls" << endl;
        cout << "  4. Dispatch most severe incident" << endl;
        cout << "  5. Search incident by ID" << endl;
        cout << "  6. Mark incident as resolved" << endl;
        cout << "  7. Delete incident" << endl;
        cout << "  8. View all incidents" << endl;
        cout << "  9. Sort and binary search" << endl;
        cout << " 10. Road network and routes" << endl;
        cout << " 11. View AVL tree and heap" << endl;
        cout << " 12. Undo last action" << endl;
        cout << " 13. Save data" << endl;
        cout << " 14. Add operator (admin only)" << endl;
        cout << "  0. Save and exit" << endl;

        int choice = readInt("Enter choice: ", 0, 14);
        switch (choice) {
            case 1:  receiveCall(); break;
            case 2:  processNextCall(); break;
            case 3:  viewWaitingCalls(); break;
            case 4:  dispatchMostSevere(); break;
            case 5:  searchById(); break;
            case 6:  resolveIncident(); break;
            case 7:  deleteIncident(); break;
            case 8:  viewAllIncidents(); break;
            case 9:  sortAndSearchMenu(); break;
            case 10: roadNetworkMenu(); break;
            case 11: showStructures(); break;
            case 12: undoLastAction(); break;
            case 13: saveAll(); break;
            case 14: addOperator(); break;
            case 0:
                saveAll();
                cout << "Goodbye, " << currentUser << "!" << endl;
                return;
        }
    }
}
