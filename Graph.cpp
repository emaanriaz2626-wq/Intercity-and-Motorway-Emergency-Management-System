#include "Graph.h"
#include <iostream>
#include <iomanip>
using namespace std;

Graph::Graph(){
    count = 0;
    for (int i = 0; i < MAX_LOCATIONS; i++) nodes[i].edges = nullptr;
}

Graph::~Graph(){
    clear();
}

int Graph::addLocation(const string& name, bool hasHospital, const string& hospitalName){
    if (count == MAX_LOCATIONS) return -1;  // array is full
    nodes[count].name = name;
    nodes[count].hasHospital = hasHospital;
    nodes[count].hospitalName = hospitalName;
    nodes[count].edges = nullptr;
    count++;
    return count - 1;
}

bool Graph::addRoad(int u, int v, int km){  // u and v are the two ends of the road. km = the leangth of the road in km.
    if (!isValid(u) || !isValid(v) || u == v || km <= 0) return false; 

    // inserting at the head of u's list
    Edge* e1 = new Edge;
    e1->to = v;
    e1->distance = km;
    e1->next = nodes[u].edges;
    nodes[u].edges = e1;

    // inserting at the head of v's list
    Edge* e2 = new Edge;
    e2->to = u;
    e2->distance = km;
    e2->next = nodes[v].edges;
    nodes[v].edges = e2;
    return true;
}

void Graph::dijkstra(int src, int dist[], int parent[]) const {
    bool visited[MAX_LOCATIONS];
    for (int i = 0; i < count; i++) {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }
    dist[src] = 0;

    for(int step = 0; step < count; step++){
        
        int u = -1;
        for (int i = 0; i < count; i++){
            if(!visited[i] && dist[i] != INF && (u == -1 || dist[i] < dist[u])){
                u = i;
            }
                
        }
        if (u == -1) break;       
        visited[u] = true;

        for (Edge* e = nodes[u].edges; e != nullptr; e = e->next){
            int v = e->to;
            if (!visited[v] && dist[u] + e->distance < dist[v]){
                dist[v] = dist[u] + e->distance;
                parent[v] = u;
            }
        }
    }
}

void Graph::printPath(const int parent[], int dest) const {
    if (parent[dest] != -1) {
        printPath(parent, parent[dest]);
        cout << " -> ";
    }
    cout << nodes[dest].name;
}

void Graph::showShortestRoute(int src, int dest) const {
    int dist[MAX_LOCATIONS], parent[MAX_LOCATIONS];
    dijkstra(src, dist, parent);
    if (dist[dest] == INF) {
        cout << "  No road connects " << nodes[src].name << " and "
             << nodes[dest].name << "." << endl;
        return;
    }
    cout << "  Shortest route: ";
    printPath(parent, dest);
    cout << "\n  Total distance: " << dist[dest] << " km" << endl;
}

bool Graph::findNearestHospital(int src, int& hospitalNode, int& distance) const {
    int dist[MAX_LOCATIONS], parent[MAX_LOCATIONS];
    dijkstra(src, dist, parent);
    hospitalNode = -1;
    distance = INF;
    for (int i = 0; i < count; i++) {
        if (nodes[i].hasHospital && dist[i] < distance) {
            distance = dist[i];
            hospitalNode = i;
        }
    }
    return hospitalNode != -1;
}

void Graph::showRouteToNearestHospital(int src) const {
    int dist[MAX_LOCATIONS], parent[MAX_LOCATIONS];
    int hospital, distance;
    if (!findNearestHospital(src, hospital, distance)) {
        cout << "  No hospital is reachable from " << nodes[src].name << "!" << endl;
        return;
    }
    dijkstra(src, dist, parent);
    cout << "  Nearest hospital: " << nodes[hospital].hospitalName
         << " (" << nodes[hospital].name << ")" << endl;
    cout << "  Route: ";
    printPath(parent, hospital);
    cout << "\n  Distance: " << distance << " km";
    // assuming an ambulance averages 80 km/h on motorway
    cout << "  (about " << (distance * 60) / 80 << " minutes at 80 km/h)" << endl;
}

void Graph::displayNetwork() const {
    cout << "\n  Road network (adjacency list):" << endl;
    for (int i = 0; i < count; i++) {
        cout << "  [" << setw(2) << i << "] " << nodes[i].name;
        if (nodes[i].hasHospital) cout << " (H)";
        cout << "\n        -> ";
        if (nodes[i].edges == nullptr) cout << "no roads";
        for (Edge* e = nodes[i].edges; e != nullptr; e = e->next) {
            cout << nodes[e->to].name << " " << e->distance << "km";
            if (e->next != nullptr) cout << ", ";
        }
        cout << endl;
    }
    cout << "  (H) = has a hospital" << endl;
}

void Graph::listLocations() const {
    for (int i = 0; i < count; i++) {
        cout << "  " << setw(2) << i << ". " << nodes[i].name;
        if (nodes[i].hasHospital) cout << " (H)";
        cout << endl;
    }
}

void Graph::listHospitals() const {
    cout << "\n  Hospitals on the network:" << endl;
    for (int i = 0; i < count; i++)
        if (nodes[i].hasHospital)
            cout << "  - " << nodes[i].hospitalName << ", " << nodes[i].name << endl;
}

int Graph::getCount() const { return count; }
bool Graph::isValid(int index) const { return index >= 0 && index < count; }

string Graph::getName(int index) const {
    if (!isValid(index)) return "Unknown";
    return nodes[index].name;
}

string Graph::getHospitalName(int index) const {
    if (!isValid(index)) return "";
    return nodes[index].hospitalName;
}

bool Graph::hasHospital(int index) const {
    return isValid(index) && nodes[index].hasHospital;
}

Edge* Graph::getEdges(int index) const {
    if (!isValid(index)) return nullptr;
    return nodes[index].edges;
}

void Graph::clear(){
    for (int i = 0; i < count; i++) {
        Edge* e = nodes[i].edges;
        while (e != nullptr) {
            Edge* temp = e;
            e = e->next;
            delete temp;
        }
        nodes[i].edges = nullptr;
    }
    count = 0;
}
