#ifndef IDPS_H
#define IDPS_H

#include <string>
#include <vector>

using namespace std;

// Structure to represent a Rule
struct Rule {
    string action;    // Action to take (e.g., "alert", "drop")
    string protocol;  // Protocol (e.g., "tcp", "udp", "icmp")
    string src_ip;    // Source IP address
    string src_port;  // Source port
    string dst_ip;    // Destination IP address
    string dst_port;  // Destination port
    string message;   // Message describing the rule
    int sid;          // SID (unique identifier)
};

// Structure to represent Network Traffic
struct Traffic {
    string src_ip;    // Source IP address
    string src_port;  // Source port
    string dst_ip;    // Destination IP address
    string dst_port;  // Destination port
    string protocol;  // Protocol (e.g., "tcp", "udp", "icmp")
    string data;      // Data associated with the traffic
};

// Function declarations
bool matchField(const string& ruleField, const string& trafficField);
void analyzeTraffic(const vector<Rule>& rules, const vector<Traffic>& traffic, const string& outputFilename);
vector<Rule> loadRules(const string& filename);
vector<Traffic> loadTraffic(const string& filename);

#endif // IDPS_H
