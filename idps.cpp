#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include "idps.h"

using namespace std;

// Function to match fields for any condition
bool matchField(const string& ruleField, const string& trafficField) {
    return ruleField == "any" || ruleField == trafficField;
}

// Function to analyze traffic based on rules and write the result to a file
void analyzeTraffic(const vector<Rule>& rules, const vector<Traffic>& traffic, const string& outputFilename) {
    ofstream resultFile(outputFilename);  // Open the result.txt file for writing
    if (!resultFile.is_open()) {
        cerr << "Error opening file: " << outputFilename << endl;
        return;
    }

    for (const auto& t : traffic) {
        bool matched = false;
        for (const auto& r : rules) {
            if (matchField(r.protocol, t.protocol) &&
                matchField(r.src_ip, t.src_ip) &&
                matchField(r.src_port, t.src_port) &&
                matchField(r.dst_ip, t.dst_ip) &&
                matchField(r.dst_port, t.dst_port)) {

                resultFile << "SRC:" << t.src_ip << ":" << t.src_port
                           << " DST:" << t.dst_ip << ":" << t.dst_port
                           << " PRO:" << (r.protocol == "icmp" ? "ICMP" : (r.protocol == "tcp" ? "TCP" : "UDP"))
                           << " ACTION:" << r.action
                           << " MSG:\"" << r.message << "\""
                           << " SID:" << r.sid << "\n";
                matched = true;
                break;
            }
        }
        if (!matched) {
            resultFile << "No matching rule for traffic SRC:" << t.src_ip << ":" << t.src_port
                       << " DST:" << t.dst_ip << ":" << t.dst_port
                       << " PRO:" << t.protocol << "\n";
        }
    }

    resultFile.close();  // Close the file after writing
}

// Function to load rules from a file
vector<Rule> loadRules(const string& filename) {
    vector<Rule> rules;
    ifstream file(filename);
    string line;

    while (getline(file, line)) {
        istringstream stream(line);
        Rule rule;
        string msg;  // Temporary variable for the message

        stream >> rule.action >> rule.protocol >> rule.src_ip >> rule.src_port
               >> rule.dst_ip >> rule.dst_port;

        // Read the message as the rest of the line (everything after the 6th element)
        getline(stream, msg);  // This reads the remaining line (the message part)
        
        // Remove the leading " SID:" and surrounding quotes from the message
        if (!msg.empty()) {
            // Remove extra spaces and quotes at the beginning
            if (msg[0] == '"') {
                msg = msg.substr(1);  // Remove leading quote
            }
            // If there's a leading SID, remove it
            size_t sid_pos = msg.find(" SID:");
            if (sid_pos != string::npos) {
                msg = msg.substr(0, sid_pos);  // Truncate everything after SID
            }
        }

        rule.message = msg;

        // Extract SID from the end of the line (after "SID:...")
        size_t sid_pos = line.find("SID:");
        if (sid_pos != string::npos) {
            string sid_str = line.substr(sid_pos + 4); // Skip "SID:"
            rule.sid = stoi(sid_str); // Convert SID to integer
        }

        rules.push_back(rule);
    }
    return rules;
}

// Function to load traffic data from a file
vector<Traffic> loadTraffic(const string& filename) {
    vector<Traffic> traffic;
    ifstream file(filename);
    string line;

    while (getline(file, line)) {
        istringstream stream(line);
        Traffic t;
        stream >> t.src_ip >> t.src_port >> t.dst_ip >> t.dst_port
               >> t.protocol >> t.data;
        traffic.push_back(t);
    }
    return traffic;
}
