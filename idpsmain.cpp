#include <iostream>
#include "idps.h"

using namespace std;

int main() {
    vector<Rule> rules = loadRules("rules.txt");
    vector<Traffic> traffic = loadTraffic("traffic.txt");

    // Analyze traffic and write the result to result.txt
    analyzeTraffic(rules, traffic, "result.txt");

    cout << "Analysis complete. Results written to result.txt." << endl;

    return 0;
}
