// ============================================================
// Incident.h  (shared by all members)
// Basic records used everywhere in the project.
// ============================================================
#ifndef INCIDENT_H
#define INCIDENT_H

#include <string>

// Status of an incident
const int STATUS_PENDING    = 0;   // registered, no ambulance sent yet
const int STATUS_DISPATCHED = 1;   // rescue team sent
const int STATUS_RESOLVED   = 2;   // case closed

// One registered emergency incident
struct Incident {
    int id;                  // unique ID, e.g. 1001
    std::string callerName;  // who reported it
    std::string type;        // Road Accident, Fire, Medical, ...
    int location;            // index of the location in the road graph
    int severity;            // 1 (low) ... 5 (critical)
    int status;              // STATUS_PENDING / DISPATCHED / RESOLVED
};

// One incoming call waiting in the call queue (not yet an incident)
struct EmergencyCall {
    std::string callerName;
    std::string type;
    int location;
    int severity;
};

inline std::string statusToString(int status) {
    if (status == STATUS_PENDING)    return "Pending";
    if (status == STATUS_DISPATCHED) return "Dispatched";
    if (status == STATUS_RESOLVED)   return "Resolved";
    return "Unknown";
}

#endif
