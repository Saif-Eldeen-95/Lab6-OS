#pragma once
#include <iostream>
#include <stdio.h>
#include <string>
#include <vector>
#include <string>
using namespace std;

struct Process {
    char id;
    int arrival_time = 0;
    int service_time = 0;
    int priority = 0;
    int remaining_time = 0;
    int finish_time = 0;
};

struct Policy {
    int algorithm;
    int quantum = -1;  // default value
};

struct SimInput {
    std::string mode;
    std::vector<Policy> policies;
    int end_time = 0;
    std::vector<Process> processes;
};