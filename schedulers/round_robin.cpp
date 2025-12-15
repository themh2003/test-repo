#include "scheduler.h"
#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

class RoundRobinScheduler : public Scheduler {
public:
    RoundRobinScheduler() : Scheduler("Round Robin") {}

    void schedule() override {
        const int quantum = 4; 
        cout << "Starting Round Robin scheduling (quantum = "
             << quantum << ")..." << endl;

        for (size_t i = 0; i < processes.size(); i++) {
            processes[i].reset_for_simulation();
        }
        sort(processes.begin(), processes.end(),
             [](Process a, Process b) {
                 if (a.arrival_time == b.arrival_time) return a.pid < b.pid;
                 return a.arrival_time < b.arrival_time;
             });

        queue<int> q;
        vector<bool> in_queue(processes.size(), false);
        int n = processes.size();
        int completed = 0;
        int next_arrival = 0;
        int time = 0;
        auto add_arrivals = [&](int current_time) {
            while (next_arrival < n &&
                   processes[next_arrival].arrival_time <= current_time) {
                q.push(next_arrival);
                in_queue[next_arrival] = true;
                next_arrival++;
            }
        };

        add_arrivals(time);
        if (q.empty() && next_arrival < n) {
            time = processes[next_arrival].arrival_time;
            add_arrivals(time);
        }

        while (completed < n) {
            if (q.empty()) {
                if (next_arrival < n) {
                    time = max(time, processes[next_arrival].arrival_time);
                    add_arrivals(time);
                    continue;
                } else {
                    break;
                }
            }

            int idx = q.front();
            q.pop();
            in_queue[idx] = false;

            Process &p = processes[idx];
            if (p.start_time < 0) p.start_time = time;

            int run_time = quantum;
            if (p.remaining_time < run_time) run_time = p.remaining_time;

            p.remaining_time -= run_time;
            time += run_time;

            add_arrivals(time);

            if (p.remaining_time == 0) {
                p.completion_time = time;
                p.calculate_metrics();
                completed++;
            } else {
                q.push(idx);
                in_queue[idx] = true;
            }
        }

        current_time = time;
        cout << "Round Robin scheduling completed." << endl;
    }
};
