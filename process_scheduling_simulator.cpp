#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;

struct Process {
    int pid;        // Process ID
    int arrival;    // Arrival Time
    int burst;      // Burst Time
    int waiting;    // Waiting Time
    int turnaround; // Turnaround Time
};

// Comparison function to sort processes by arrival time
bool compareByArrival(Process a, Process b) {
    return a.arrival < b.arrival;
}

// Function to display results
void displayResults(vector<Process> &p) {
    float total_wait = 0, total_turn = 0;
    cout << "\nPID\tArrival\tBurst\tWaiting\tTurnaround\n";
    for (auto &pr : p) {
        cout << "P" << pr.pid << "\t" << pr.arrival << "\t"
             << pr.burst << "\t" << pr.waiting << "\t" << pr.turnaround << "\n";
        total_wait += pr.waiting;
        total_turn += pr.turnaround;
    }
    cout << "\nAverage Waiting Time: " << total_wait / p.size();
    cout << "\nAverage Turnaround Time: " << total_turn / p.size() << endl;
}

// ---------- FCFS ----------
void FCFS(vector<Process> p) {
    cout << "\n===== FCFS Scheduling =====\n";

    // Sort processes by arrival time
    sort(p.begin(), p.end(), compareByArrival);

    int current = 0;
    for (auto &pr : p) {
        if (current < pr.arrival) current = pr.arrival;
        pr.waiting = current - pr.arrival;
        current += pr.burst;
        pr.turnaround = pr.waiting + pr.burst;
    }

    displayResults(p);
}

// ---------- SJF (Non-preemptive) ----------
void SJF(vector<Process> p) {
    cout << "\n===== SJF Scheduling =====\n";
    int n = p.size(), current = 0, completed = 0;
    vector<bool> done(n, false);

    while (completed < n) {
        int idx = -1, minBurst = 1e9;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= current && p[i].burst < minBurst) {
                minBurst = p[i].burst;
                idx = i;
            }
        }
        if (idx == -1) { current++; continue; }

        p[idx].waiting = current - p[idx].arrival;
        current += p[idx].burst;
        p[idx].turnaround = p[idx].waiting + p[idx].burst;
        done[idx] = true;
        completed++;
    }

    displayResults(p);
}

// ---------- Round Robin ----------
void RoundRobin(vector<Process> p, int quantum) {
    cout << "\n===== Round Robin Scheduling =====\n";
    queue<int> q;
    vector<int> remaining(p.size());
    for (int i = 0; i < p.size(); i++) remaining[i] = p[i].burst;

    int current = 0;
    q.push(0);
    vector<bool> inQueue(p.size(), false);
    inQueue[0] = true;

    while (!q.empty()) {
        int i = q.front(); q.pop();
        if (p[i].arrival > current) current = p[i].arrival;

        int time = min(quantum, remaining[i]);
        remaining[i] -= time;
        current += time;

        // Add new processes that arrived during this time
        for (int j = 0; j < p.size(); j++) {
            if (!inQueue[j] && p[j].arrival <= current && remaining[j] > 0) {
                q.push(j);
                inQueue[j] = true;
            }
        }

        if (remaining[i] > 0)
            q.push(i);
        else {
            p[i].turnaround = current - p[i].arrival;
            p[i].waiting = p[i].turnaround - p[i].burst;
        }
    }

    displayResults(p);
}

// ---------- Main Function ----------
int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> processes(n);
    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        cout << "Enter Arrival and Burst time for Process " << i + 1 << ": ";
        cin >> processes[i].arrival >> processes[i].burst;
    }

    FCFS(processes);
    SJF(processes);

    int quantum;
    cout << "\nEnter Quantum for Round Robin: ";
    cin >> quantum;
    RoundRobin(processes, quantum);

    return 0;
}
