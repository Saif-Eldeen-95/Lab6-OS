
#include <vector>

struct Process {
    char id;
    int arrival_time;
    int service_time;
    int Priority;
};
struct Policy{
    int algorithm;
    int quantum;
};
struct SimInput{
    std::vector<Policy> policies;
    std::vector<Process> processes;
};

