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
SimInput parseInput() {
    SimInput input;
    std::string policiesLine;
    int n;
    // mode , policies , end_time , n
    std::cin >> input.mode >> policiesLine >> input.end_time >> n;
    // separating line 2 by , 
    std::stringstream ss(policiesLine);
    std::string token;
    while (std::getline(ss, token, ',')) {
        Policy p;
        size_t dash = token.find('-');
        if (dash == std::string::npos) {
            p.algorithm = std::stoi(token);                     // if no dash, then no q (it's just the algorithm number)
        } else {
            p.algorithm = std::stoi(token.substr(0, dash));     // if there is a dash, then the part before it is the algorithm number
            p.quantum   = std::stoi(token.substr(dash + 1));    // the part after it is the quantum number
        }
        input.policies.push_back(p);                            // add the policy to the vector
    }
    // the processes: A,0,3  ->  character, comma, number, comma, number
    for (int i = 0; i < n; i++) {
        Process p;
        char comma;
        std::cin >> p.id >> comma >> p.arrival_time >> comma >> p.service_time;
        p.priority = p.service_time;       // same number, the algorithm uses the one it needs 
        p.remaining_time = p.service_time;
        input.processes.push_back(p);
    }
    return input;
}