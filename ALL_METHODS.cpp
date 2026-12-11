#include <iostream>
#include <vector>
#include <queue>
#include <deque>
#include <string>
#include <sstream>
#include <cstdio>
#include <cmath>
using namespace std;

struct Process {
    char name;
    int arrival;
    int service;            // used in aging ->  the priority
    int remaining;          // remained time to finish
    int finish;             // if = 0 ->  not finish yet
    int level;              // used in feedback -> which qeueu
    int priority;           // first priority, never change
    int currentPrio;        // this one go up when process wait
    vector<char> timeline;
};

// here we go on all process and make the timeline all spaces
void timeline_spaces(vector<Process>& p, int last) {
    for (int i = 0; i < (int)p.size(); i++) {
        p[i].timeline.assign(last, ' ');
    }
}

// here we see who is running now and put '*' for him and who wait put '.'
void update_timeline_runprocess(vector<Process>& p, int cur, int t) {
    for (int i = 0; i < (int)p.size(); i++) {
        if (i == cur) p[i].timeline[t] = '*';
        else if (p[i].arrival <= t && p[i].remaining > 0)    p[i].timeline[t] = '.';
        
    }
}

// here for running process -> decrement re_time -> then (if re_time = 0 -> finish = t + 1)
void update_remain_runprocess(vector<Process>& p, int cur, int t) {
    if (cur != -1) {
        p[cur].remaining--;
        if (p[cur].remaining == 0)  p[cur].finish = t + 1;
        
    }
}

// FCFS -> who come first work first and no anyone can take cpu from him untill he finish his work
// the var -> cur -> is used to be as index of the running process now
void fcfs(vector<Process>& p, int last) {
    timeline_spaces(p, last);
    int cur = -1;
    int n = p.size();

    for (int t = 0; t < last; t++) {
        if (cur == -1 || p[cur].remaining == 0) {
            cur = -1;
            for (int i = 0; i < n; i++) {
                if (p[i].arrival <= t && p[i].remaining > 0) {
                    if (cur == -1 || p[i].arrival < p[cur].arrival) {
                        cur = i; // here give the cur the index of the running one
                    }
                }
            }
        }
        update_timeline_runprocess(p, cur, t);
        update_remain_runprocess(p, cur, t);
    }

}

// Round Robin -> every process take q time then wait 
// inside the large loop [[[[[[ 1st loop: put all new arrived process in the queue ||||||||||  if (running one finish/use all q -> we take him out) else ( still not finish ->put him in the end of queue) ||||||||| third if CPU is free we take the first one in queue ]]]]]]]]]]]]]
// the var -> used -> is used to track if the run process now finish all q 
void rr(vector<Process>& p, int q, int last) {
    timeline_spaces(p, last);
    queue<int> ready;
    int cur = -1;
    int used = 0;
    int n = p.size();

    for (int t = 0; t < last; t++) {
        for (int i = 0; i < n; i++) {
            if (p[i].arrival == t) 
                ready.push(i);
        }

        if (cur != -1 && (p[cur].remaining == 0 || used == q)) {
            if (p[cur].remaining > 0) 
                ready.push(cur);
            cur = -1;
        }

        if (cur == -1 && !ready.empty()) {
            cur = ready.front();
            ready.pop();
            used = 0;
        }

        update_timeline_runprocess(p, cur, t);
        update_remain_runprocess(p, cur, t);

        if (cur != -1)
            used++;
    }
}

// SPN -> the shortest process 
void spn(vector<Process>& p, int last) {
    timeline_spaces(p, last);
    int cur = -1;
    int n = p.size();

    for (int t = 0; t < last; t++) {
        if (cur == -1 || p[cur].remaining == 0) {                    // if no run process or if a process finish
            cur = -1;
            for (int i = 0; i < n; i++) {
                if (p[i].arrival <= t && p[i].remaining > 0) {      // check first that the process come before t and still has unfinished work
                    // select smallest service time but if  equal -> take who arrive first
                    if (cur == -1 || p[i].service < p[cur].service || (p[i].service == p[cur].service && p[i].arrival < p[cur].arrival)) {
                        cur = i;
                    }
                }
            }
        }

        update_timeline_runprocess(p, cur, t);
        update_remain_runprocess(p, cur, t);
    }
}

// SRT : akl remaining time -> (preemptive)
// the var -> best ->  is used to pick the winner each tick before updating cur
void srt(vector<Process>& p, int last) {
    timeline_spaces(p, last);
    int cur = -1;
    int n = p.size(); 

    for (int t = 0; t < last; t++) {
        int best = -1;

        if (cur != -1 && p[cur].remaining > 0) best = cur;                                                               // there is run process and still not finish -> he is the best at first
        for (int i = 0; i < n; i++) {
            if (p[i].arrival > t || p[i].remaining == 0) continue;                                                       // skip if still not come or if finish
            if (best == -1 || p[i].remaining < p[best].remaining)  best = i;                                             // if there is who has remaing lower , take his place    
            else if (best != cur && p[i].remaining == p[best].remaining &&  p[i].arrival < p[best].arrival) best = i;    // tie with earlier arrival when not keeping cur
        }
        cur = best;
        update_timeline_runprocess(p, cur, t);
        update_remain_runprocess(p, cur, t);
    }
}

// HRRN : highest ratio go first
void hrrn(vector<Process>& p, int last) {
    timeline_spaces(p, last);
    int cur = -1;
    int n = p.size();
    for (int t = 0; t < last; t++) {
        if (cur == -1 || p[cur].remaining == 0) {    // if nothing run or if the process finish -> so we can select process to run
            cur = -1;
            double best = 0;
            for (int i = 0; i < n ; i++) {
                if (p[i].arrival <= t && p[i].remaining > 0) {
                    double wait = (double) t - p[i].arrival ;
                    double ratio = (double)( wait + p[i].service) / p[i].service;       //calc for every wait process -> (waiting + service) / service
                    if (ratio > best || (ratio == best && (cur == -1 || p[i].arrival < p[cur].arrival))) {        //tie with who come first 
                        best = ratio;
                        cur = i;
                    }
                }
            }
            // the selected is run untill finish
        }

        update_timeline_runprocess(p, cur, t);
        update_remain_runprocess(p, cur, t);
    }
}

//Feedback : many queues, process bye bye -> go to wait in queue when use its time
//the var -> left -> used to track how much time reamined but in th equantum for the process
void feedback(vector<Process>& p, bool power, int last) {
    timeline_spaces(p, last);
    int numQueues = last + 1;  
    vector<queue<int> > levels(numQueues);
    int cur = -1;
    int left = 0;
    int n = p.size();

    for (int t = 0; t < last; t++) {
        for (int i = 0; i < n; i++) {
            if (p[i].arrival == t) {  // any process new -> so go to level zero
                p[i].level = 0;
                levels[0].push(i);
            }
        }

        if (cur != -1 && left == 0) {                // if the process if finish the quatum and still not finish its work 
            for (int k = 0; k < numQueues; k++) {
                if (!levels[k].empty()) {            //if ther is a process wait -> so go down one level, if no one wait -> same level
                    p[cur].level++;
                    break;
                }
            }
            levels[p[cur].level].push(cur);         //  put it in the end of its queue and make cur = -1(no one run now)
            cur = -1;
        }

        if (cur == -1) {                            // here nothing run -> so we want to select a one -> will select the highest queue and his quantum (2^k if power, else 1)
            for (int k = 0; k < numQueues; k++) {
                if (!levels[k].empty()) {
                    cur = levels[k].front();
                    levels[k].pop();
                    if (power)             
                       left = (int)pow(2, k);
                    else     
                        left = 1;
                    break;
                }
            }
        }

        update_timeline_runprocess(p, cur, t);
        update_remain_runprocess(p, cur, t);

        if (cur != -1) { // here we update the quantum of the running process and if it become 0 after -- so it finish
            left--;
            if (p[cur].remaining == 0)    cur = -1;
        
        }
    }
}

// Aging : the fair here -> as waiting process get more priority -> nradi kolh -> mahdsh be sad
void aging(vector<Process>& p, int q, int last) {
    timeline_spaces(p, last);
    deque<int> ready;
    int cur = -1;
    int used = 0;
    int n = p.size();

    for (int i = 0; i < n; i++) {
        p[i].priority = p[i].service;                      
        p[i].currentPrio = p[i].service;                   
    }

    for (int t = 0; t < last; t++) {
        for (int i = 0; i < n; i++) {
            if (p[i].arrival == t)                               // process who come  now -> put him in the ready queue
              ready.push_back(i);
        }

        if (cur == -1 || used == q) {                           // no any rune or a run process use all the quantum -> we want to  select
            used = 0;
            int waiting_p = ready.size();
            for (int i = 0; i < waiting_p; i++) {               // every waiting process get +1 priority 
                p[ready[i]].currentPrio++;
            }
            if (cur != -1) {                                    // there is run process and finish its quantum -> go to his first priority and go to the queue
                p[cur].currentPrio = p[cur].priority;
                ready.push_back(cur);
                cur = -1;
            }
            if (!ready.empty()) {                             // there is process waiting -> select the highest priority
                int best = 0;
                for (int i = 1; i < (int)ready.size(); i++) {
                    if (p[ready[i]].currentPrio > p[ready[best]].currentPrio)   best = i; // this one has higher priority -> take his place  
                }
                cur = ready[best];                         // here give the cur the index of the selected one
                ready.erase(ready.begin() + best);         // nkrosho bra queue bec he run now
            }
        }
        if (cur != -1)  used++;                                    // there is run process -> he use one more time from q
        update_timeline_runprocess(p, cur, t);          
    }
}
