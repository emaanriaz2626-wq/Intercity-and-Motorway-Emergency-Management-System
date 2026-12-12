// Edge weight = distance in km.

#define GRAPH_H

#include <string>

const int MAX_LOCATIONS = 50;
const int INF = 1000000000;   

struct Edge {
    int to;          // index of the neighbour location
    int distance;    // in km
    Edge* next;
};

struct Location {
    std::string name;
    bool hasHospital;
    std::string hospitalName;
    Edge* edges;     // head of this location's adjacency list
};

class Graph {
private:
    Location nodes[MAX_LOCATIONS];
    int count;

    void printPath(const int parent[], int dest) const;

public:
    Graph();
    ~Graph();

    int addLocation(const std::string& name, bool hasHospital, const std::string& hospitalName);
    bool addRoad(int u, int v, int km);   // adds the road in both directions

    // Fills dist[] and parent[] with shortest distances from src.
    void dijkstra(int src, int dist[], int parent[]) const;

    void showShortestRoute(int src, int dest) const;
    // Finds the closest hospital to src. Returns false if none reachable.
    bool findNearestHospital(int src, int& hospitalNode, int& distance) const;
    void showRouteToNearestHospital(int src) const;

    void displayNetwork() const;
    void listLocations() const;
    void listHospitals() const;

    int getCount() const;
    bool isValid(int index) const;
    std::string getName(int index) const;
    std::string getHospitalName(int index) const;
    bool hasHospital(int index) const;
    Edge* getEdges(int index) const;
    void clear();
};

#endif
