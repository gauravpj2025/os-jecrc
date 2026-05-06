/**
 * Program: CPU Scheduling Algorithm (SJF - Non-Preemptive)
 * Description: Calculates execution order based on Shortest Job First.
 * Logic: Single main function implementation using a Ready Queue.
 */

#include <iostream>
#include <vector>
#include <iomanip> // For clean table formatting

using namespace std;

// Structure to hold process attributes
struct Process {
    int id;             // Process ID
    int arrival_time;   // Time process arrives
    int burst_time;     // CPU time required
    int completion_time;// Time process finishes
    int turn_around_time;// Total time in system
    int waiting_time;   // Total time waiting
};

int main() {
    // --- 1. INPUT SECTION ---
    int num_processes;

    cout << "------------------------------------------\n";
    cout << "   SJF Scheduling (Non-Preemptive)        \n";
    cout << "------------------------------------------\n";
    
    cout << "Enter the total number of processes: ";
    cin >> num_processes;

    // Create the main list of processes
    vector<Process> processes(num_processes);

    cout << "\n--- Enter Process Details ---\n";
    for (int i = 0; i < num_processes; i++) {
        processes[i].id = i + 1;
        cout << "[Process " << i + 1 << "]\n";
        cout << "   Arrival Time: ";
        cin >> processes[i].arrival_time;
        cout << "   Burst Time:   ";
        cin >> processes[i].burst_time;
        cout << endl;
    }

    // --- 2. LOGIC SECTION (SJF ALGORITHM) ---
    
    int current_time = 0;
    int completed_count = 0;
    
    // Tracks if a specific process is done (True/False)
    vector<bool> is_completed(num_processes, false);

    // Keep running until everyone is finished
    while (completed_count < num_processes) {
        
        // Step A: Build the "Ready Queue"
        // (Find everyone who has Arrived and is NOT Done)
        vector<int> available_processes;
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time <= current_time && !is_completed[i]) {
                available_processes.push_back(i);
            }
        }

        // Step B: Check if the CPU is Idle
        if (available_processes.empty()) {
            current_time++; // No one is here, tick the clock
        } 
        else {
            // Step C: Find the Shortest Job in the Waiting Line
            
            // Assume the first person in line is the winner initially
            int shortest_job_idx = available_processes[0];

            // Compare against everyone else in the line
            for (size_t i = 1; i < available_processes.size(); i++) {
                int current_idx = available_processes[i];

                // Is the current person shorter than our current winner?
                if (processes[current_idx].burst_time < processes[shortest_job_idx].burst_time) {
                    shortest_job_idx = current_idx;
                }
                // Tie-Breaker: If equal burst time, pick the one who arrived earlier
                else if (processes[current_idx].burst_time == processes[shortest_job_idx].burst_time) {
                    if (processes[current_idx].arrival_time < processes[shortest_job_idx].arrival_time) {
                        shortest_job_idx = current_idx;
                    }
                }
            }

            // Step D: Execute the Winner (Non-Preemptive)
            // 'p' is a Reference (&) to the actual process in the list
            Process& p = processes[shortest_job_idx];

            current_time += p.burst_time; // Jump time forward by the burst amount
            
            // Calculate Metrics
            p.completion_time = current_time;
            p.turn_around_time = p.completion_time - p.arrival_time;
            p.waiting_time = p.turn_around_time - p.burst_time;

            // Mark as finished
            is_completed[shortest_job_idx] = true;
            completed_count++;
        }
    }

    // --- 3. OUTPUT SECTION (PRINT TABLE) ---
    
    const int width = 14; // Formatting width
    cout << "\n------------------------------------------------------------------------------------\n";
    cout << left << setw(width) << "Process ID"
         << left << setw(width) << "Arrival"
         << left << setw(width) << "Burst"
         << left << setw(width) << "Completion"
         << left << setw(width) << "TurnAround"
         << left << setw(width) << "Waiting" << endl;
    cout << "------------------------------------------------------------------------------------\n";

    double total_wt = 0;
    double total_tat = 0;

    for (int i = 0; i < num_processes; i++) {
        cout << left << setw(width) << processes[i].id
             << left << setw(width) << processes[i].arrival_time
             << left << setw(width) << processes[i].burst_time
             << left << setw(width) << processes[i].completion_time
             << left << setw(width) << processes[i].turn_around_time
             << left << setw(width) << processes[i].waiting_time << endl;

        total_wt += processes[i].waiting_time;
        total_tat += processes[i].turn_around_time;
    }
    cout << "------------------------------------------------------------------------------------\n";
    
    // Print Averages
    cout << fixed << setprecision(2);
    cout << "\nAverage Waiting Time:    " << (total_wt / num_processes) << endl;
    cout << "Average Turnaround Time: " << (total_tat / num_processes) << endl;

    return 0;
}