#include "scheduler.h"
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
class FCFSScheduler : public Scheduler {
public:
    FCFSScheduler() : Scheduler("First Come First Serve (FCFS)") {}

    void schedule() override {
        cout << "Starting FCFS scheduling..." << endl;

        for (size_t i = 0; i < processes.size(); i++) {
            processes[i].reset_for_simulation();
        }
        sort(processes.begin(), processes.end(),
             [](Process a, Process b) {
                 if (a.arrival_time == b.arrival_time) return a.pid < b.pid;
                 return a.arrival_time < b.arrival_time;
             });

        int time = 0;
        for (size_t i = 0; i < processes.size(); i++) {
            Process &p = processes[i];

            if (time < p.arrival_time) {
                time = p.arrival_time;
            }

            if (p.start_time < 0) p.start_time = time;

            p.remaining_time = p.burst_time;
            time += p.remaining_time;
            p.completion_time = time;
            p.remaining_time = 0;
            p.calculate_metrics();
        }

        current_time = time;
        cout << "FCFS scheduling completed." << endl;
    }
};
