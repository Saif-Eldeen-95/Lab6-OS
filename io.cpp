#include "structs.h"
#include <iostream>
#include <stdio.h>
#include <sstream>
#include <string>

// Removes a trailing '\r' (in case the input file has Windows line endings)
static void stripCR(std::string &s) {
    if (!s.empty() && s.back() == '\r') s.pop_back();
}

// function parse reads the whole input from stdin and returns it as a SimInput
SimInput parse_input() {
    SimInput input;
    std::string line;

    // Line 1: "trace" or "stats"
    std::getline(std::cin, input.mode);
    stripCR(input.mode);

    // Line 2: comma-separated policies, e.g. "1,2-4,3"
    std::getline(std::cin, line);
    stripCR(line);
    std::stringstream policyStream(line);
    std::string token;
    while (std::getline(policyStream, token, ',')) {
        Policy p;
        size_t dash = token.find('-');
        if (dash == std::string::npos) {
            p.algorithm = std::stoi(token);                  // no quantum, e.g. "3"
        } else {
            p.algorithm = std::stoi(token.substr(0, dash));  // e.g. "2-4" -> 2
            p.quantum   = std::stoi(token.substr(dash + 1)); //            -> 4
        }
        input.policies.push_back(p);
    }

    // Line 3: last instant of the simulation
    std::getline(std::cin, line);
    stripCR(line);
    input.end_time = std::stoi(line);

    // Line 4: number of processes
    std::getline(std::cin, line);
    stripCR(line);
    int n = std::stoi(line);

    // Lines 5..: one process per line, e.g. "A,0,3"
    for (int i = 0; i < n; i++) {
        std::getline(std::cin, line);
        stripCR(line);
        std::stringstream ps(line);
        std::string name, second, third;
        std::getline(ps, name, ',');
        std::getline(ps, second, ',');
        std::getline(ps, third, ',');

        Process p;
        p.id = name[0];
        p.arrival_time = std::stoi(second);
        // Third field is service time (algorithms 1-7) or priority (algorithm 8).
        // Store it in both; each algorithm uses the one it needs.
        p.service_time = std::stoi(third);
        p.priority = p.service_time;
        p.remaining_time = p.service_time;
        input.processes.push_back(p);
    }

    return input;
}