#include "scheduler.h"
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class SJFScheduler : public Scheduler {
public:
    SJFScheduler() : Scheduler("Shortest Job First (SJF)") {}

    void schedule() override {
        cout << "Starting SJF scheduling..." << endl;

        for (size_t i = 0; i < processes.size(); i++) {
            processes[i].reset_for_simulation();
        }

        vector<Process*> remaining;
        for (size_t i = 0; i < processes.size(); i++) {
            remaining.push_back(&processes[i]);
        }

        int time = 0;
        while (!remaining.empty()) {
            vector<Process*> ready;
            for (size_t i = 0; i < remaining.size(); i++) {
                if (remaining[i]->arrival_time <= time) {
                    ready.push_back(remaining[i]);
                }
            }

            if (ready.empty()) {
                int next_arrival = remaining[0]->arrival_time;
                for (size_t i = 1; i < remaining.size(); i++) {
                    if (remaining[i]->arrival_time < next_arrival) {
                        next_arrival = remaining[i]->arrival_time;
                    }
                }
                time = next_arrival;
                continue;
            }
            Process* chosen = ready[0];
            for (size_t i = 1; i < ready.size(); i++) {
                if (ready[i]->burst_time < chosen->burst_time ||
                   (ready[i]->burst_time == chosen->burst_time &&
                    ready[i]->pid < chosen->pid)) {
                    chosen = ready[i];
                }
            }

            if (chosen->start_time < 0) chosen->start_time = time;
            chosen->remaining_time = chosen->burst_time;
            time += chosen->remaining_time;
            chosen->completion_time = time;
            chosen->remaining_time = 0;
            chosen->calculate_metrics();
            for (size_t i = 0; i < remaining.size(); i++) {
                if (remaining[i] == chosen) {
                    remaining.erase(remaining.begin() + i);
                    break;
                }
            }
        }

        current_time = time;
        cout << "SJF scheduling completed." << endl;
    }
};
