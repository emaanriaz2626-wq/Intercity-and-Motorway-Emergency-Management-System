#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include "IncidentList.h"
#include "CallQueue.h"
#include "Graph.h"

class FileManager {
public:
    // incidents.txt-> id|caller|type|location|severity|status
    static bool saveIncidents(const IncidentList& list, const std::string& path);
    static int  loadIncidents(IncidentList& list, const std::string& path);

    // calls.txt->caller|type|location|severity   (front of queue first)
    static bool saveCalls(const CallQueue& queue, const std::string& path);
    static int  loadCalls(CallQueue& queue, const std::string& path);

    // map.txt ->[LOCATIONS] name|hasHospital|hospitalName
    //            [ROADS]     from|to|km
    static bool saveMap(const Graph& g, const std::string& path);
    static bool loadMap(Graph& g, const std::string& path);
};

#endif
