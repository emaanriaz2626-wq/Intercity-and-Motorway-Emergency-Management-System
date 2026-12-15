#include "FileManager.h"
#include "Utils.h"
#include <fstream>
#include <cstdlib>
using namespace std;

bool FileManager::saveIncidents(const IncidentList& list, const string& path) {
    ofstream out(path.c_str());
    if (!out) return false;
    for (ListNode* n = list.getHead(); n != nullptr; n = n->next) {
        const Incident& i = n->data;
        out << i.id << "|" << i.callerName << "|" << i.type << "|"
            << i.location << "|" << i.severity << "|" << i.status << "\n";
    }
    return true;
}

int FileManager::loadIncidents(IncidentList& list, const string& path) {
    ifstream in(path.c_str());
    if (!in) return 0;               // no file yet, start empty
    string line, parts[6];
    int loaded = 0;
    while (getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        if (splitLine(line, parts, 6) != 6) continue;   // skip bad lines
        Incident inc;
        inc.id = atoi(parts[0].c_str());
        inc.callerName = parts[1];
        inc.type = parts[2];
        inc.location = atoi(parts[3].c_str());
        inc.severity = atoi(parts[4].c_str());
        inc.status = atoi(parts[5].c_str());
        list.add(inc);
        loaded++;
    }
    return loaded;
}

bool FileManager::saveCalls(const CallQueue& queue, const string& path) {
    ofstream out(path.c_str());
    if (!out) return false;
    for (QueueNode* n = queue.getFront(); n != nullptr; n = n->next) {
        out << n->call.callerName << "|" << n->call.type << "|"
            << n->call.location << "|" << n->call.severity << "\n";
    }
    return true;
}

int FileManager::loadCalls(CallQueue& queue, const string& path) {
    ifstream in(path.c_str());
    if (!in) return 0;
    string line, parts[4];
    int loaded = 0;
    while (getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        if (splitLine(line, parts, 4) != 4) continue;
        EmergencyCall c;
        c.callerName = parts[0];
        c.type = parts[1];
        c.location = atoi(parts[2].c_str());
        c.severity = atoi(parts[3].c_str());
        queue.enqueue(c);
        loaded++;
    }
    return loaded;
}

bool FileManager::saveMap(const Graph& g, const string& path) {
    ofstream out(path.c_str());
    if (!out) return false;
    out << "# Road map. Locations are numbered from 0 in the order listed.\n";
    out << "[LOCATIONS]\n";
    for (int i = 0; i < g.getCount(); i++)
        out << g.getName(i) << "|" << (g.hasHospital(i) ? 1 : 0) << "|"
            << g.getHospitalName(i) << "\n";
    out << "[ROADS]\n";
    for (int u = 0; u < g.getCount(); u++)
        for (Edge* e = g.getEdges(u); e != nullptr; e = e->next)
            if (u < e->to)   // each road is stored twice in memory, save once
                out << u << "|" << e->to << "|" << e->distance << "\n";
    return true;
}

bool FileManager::loadMap(Graph& g, const string& path) {
    ifstream in(path.c_str());
    if (!in) return false;
    g.clear();
    string line, parts[3];
    int section = 0;   // 1 = locations, 2 = roads
    while (getline(in, line)) {
        if (!line.empty() && line[line.length() - 1] == '\r')
            line.erase(line.length() - 1);
        if (line.empty() || line[0] == '#') continue;
        if (line == "[LOCATIONS]") { section = 1; continue; }
        if (line == "[ROADS]")     { section = 2; continue; }

        if (splitLine(line, parts, 3) != 3) continue;
        if (section == 1)
            g.addLocation(parts[0], parts[1] == "1", parts[2]);
        else if (section == 2)
            g.addRoad(atoi(parts[0].c_str()), atoi(parts[1].c_str()), atoi(parts[2].c_str()));
    }
    return g.getCount() > 0;
}
