#include "performance.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <numeric>

using namespace std;

PerformanceMetrics::PerformanceMetrics(const std::vector<Process>& procs, const GanttChart& chart)
    : processes(procs), gantt(chart) {}

double PerformanceMetrics::calculate_average_turnaround_time() const {
    if (processes.empty()) return 0.0;
    double sum = 0.0;
    for (size_t i = 0; i < processes.size(); ++i) {
        const Process &p = processes[i];
        double tat = double(p.completion_time - p.arrival_time);
        sum += tat;
    }
    return sum / processes.size();
}

double PerformanceMetrics::calculate_average_waiting_time() const {
    if (processes.empty()) return 0.0;
    double sum = 0.0;
    for (size_t i = 0; i < processes.size(); ++i) {
        const Process &p = processes[i];
        double tat = double(p.completion_time - p.arrival_time);
        double wt = tat - double(p.burst_time);
        sum += wt;
    }
    return sum / processes.size();
}

double PerformanceMetrics::calculate_average_response_time() const {
    if (processes.empty()) return 0.0;
    double sum = 0.0;
    for (size_t i = 0; i < processes.size(); ++i) {
        const Process &p = processes[i];
        double rt = double(p.start_time - p.arrival_time);
        sum += rt;
    }
    return sum / processes.size();
}
double PerformanceMetrics::calculate_throughput() const {
    double total_time = double(get_total_time());
    if (total_time <= 0.0) return 0.0;
    return double(get_total_processes()) / total_time;
}
double PerformanceMetrics::calculate_cpu_utilization() const {
    int total_time = get_total_time();
    if (total_time <= 0) return 0.0;
    int busy = 0;
    for (const auto &p : processes) busy += p.burst_time;

    double util = (double(busy) / double(total_time)) * 100.0;
    return util;
}

void PerformanceMetrics::print_summary() const {
    if (!is_valid_metrics()) {
        cout << "Invalid process timing data. Cannot compute performance metrics.\n";
        return;
    }

    cout << fixed << setprecision(2);
    cout << "=== Performance Summary ===\n";
    cout << "Processes simulated : " << get_total_processes() << "\n";
    cout << "Total time          : " << get_total_time() << "\n";
    cout << "Average Turnaround  : " << calculate_average_turnaround_time() << "\n";
    cout << "Average Waiting     : " << calculate_average_waiting_time() << "\n";
    cout << "Average Response    : " << calculate_average_response_time() << "\n";
    cout << "Throughput (proc/unit time): " << calculate_throughput() << "\n";
    cout << "CPU Utilization (%) : " << calculate_cpu_utilization() << "\n";
    cout << "===========================\n";
}

void PerformanceMetrics::print_detailed() const {
    if (!is_valid_metrics()) {
        cout << "Invalid process timing data. Cannot compute performance metrics.\n";
        return;
    }

    cout << "=== Detailed Performance Metrics ===\n";
    print_process_metrics();
    cout << "\nGantt Chart:\n";
    gantt.print_detailed();
    cout << "====================================\n";
}

void PerformanceMetrics::print_process_metrics() const {
    cout << left << setw(6) << "PID"
         << setw(10) << "Arrival"
         << setw(8) << "Burst"
         << setw(10) << "Start"
         << setw(12) << "Completion"
         << setw(12) << "Turnaround"
         << setw(10) << "Waiting"
         << setw(10) << "Response" << "\n";

    for (const auto &p : processes) {
        int tat = p.completion_time - p.arrival_time;
        int wt = tat - p.burst_time;
        int rt = p.start_time - p.arrival_time;
        cout << left << setw(6) << p.pid
             << setw(10) << p.arrival_time
             << setw(8) << p.burst_time
             << setw(10) << p.start_time
             << setw(12) << p.completion_time
             << setw(12) << tat
             << setw(10) << wt
             << setw(10) << rt << "\n";
    }
}

int PerformanceMetrics::get_total_time() const {
    if (processes.empty()) return 0;
    int min_arrival = processes[0].arrival_time;
    int max_completion = processes[0].completion_time;
    for (size_t i = 1; i < processes.size(); ++i) {
        if (processes[i].arrival_time < min_arrival) min_arrival = processes[i].arrival_time;
        if (processes[i].completion_time > max_completion) max_completion = processes[i].completion_time;
    }
    int total = max_completion - min_arrival;
    if (total <= 0) {
        total = max_completion;
    }
    return total;
}

int PerformanceMetrics::get_total_processes() const {
    return static_cast<int>(processes.size());
}
bool PerformanceMetrics::is_valid_metrics() const {
    for (const auto& process : processes) {
        if (process.start_time < 0 || process.completion_time < 0) {
            return false;
        }
        if (process.completion_time < process.start_time) {
            return false;
        }
        if (process.start_time < process.arrival_time) {
            return false;
        }
    }
    return true;
}
