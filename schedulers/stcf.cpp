#include "scheduler.h"
#include <iostream>
#include <vector>
#include <limits>
using namespace std;

class STCFScheduler : public Scheduler {
public:
    STCFScheduler() : Scheduler("Shortest Time to Completion First (STCF)") {}

    void schedule() override {
        cout << "Starting STCF scheduling..." << endl;

        for (size_t i = 0; i < processes.size(); i++) {
            processes[i].reset_for_simulation();
            processes[i].remaining_time = processes[i].burst_time;
        }

        int n = processes.size();
        int completed = 0;
        int time = 0;

        while (completed < n) {
            int idx = -1;
            int min_rem = numeric_limits<int>::max();
            for (int i = 0; i < n; i++) {
                if (processes[i].arrival_time <= time &&
                    processes[i].remaining_time > 0) {
                    if (processes[i].remaining_time < min_rem) {
                        min_rem = processes[i].remaining_time;
                        idx = i;
                    } else if (processes[i].remaining_time == min_rem &&
                               processes[i].pid < processes[idx].pid) {
                        idx = i;
                    }
                }
            }

            if (idx == -1) {
                int next_arrival = numeric_limits<int>::max();
                for (int i = 0; i < n; i++) {
                    if (processes[i].remaining_time > 0 &&
                        processes[i].arrival_time < next_arrival) {
                        next_arrival = processes[i].arrival_time;
                    }
                }
                if (next_arrival != numeric_limits<int>::max()) {
                    time = next_arrival;
                } else {
                    time++;
                }
                continue;
            }

            Process &p = processes[idx];
            if (p.start_time < 0) p.start_time = time;
            p.remaining_time -= 1;
            time += 1;

            if (p.remaining_time == 0) {
                p.completion_time = time;
                p.calculate_metrics();
                completed++;
            }
        }

        current_time = time;
        cout << "STCF scheduling completed." << endl;
    }
};
