#include "structs.h"
#include "io.cpp"
#include <vector>

vector<string> fcfs(vector<Process> procs, int end_time){
    vector<string> result;
    int t = 0;
    for (Process p : procs){
        if (t < p.arrival_time){
            t = p.arrival_time;
        }    
        t += p.service_time;
        p.finish_time = t;
        result.push_back(string(1, p.id) + " " + to_string(t));
    }
    return result;
}
// int main(){
//     SimInput input = parseInput();
//     vector<string> result = fcfs(input.processes, input.end_time);
// }