/**
 * Program: CPU Scheduling Algorithm (SRTF / SJF Preemptive)
 * Description: Shortest Remaining Time First.
 * Logic: Checks for the shortest job at EVERY time unit.
 */

#include <iostream>
#include <vector>
#include <iomanip> // For clean table formatting
#include <climits> // For INT_MAX (used for initial comparison)

using namespace std;

struct Process {
    int id;             // Process ID
    int arrival_time;   // Time process arrives
    int burst_time;     // Original CPU time required
    int remaining_time; // Time left to complete execution
    int completion_time;// Time process finishes
    int turn_around_time;// Total time in system
    int waiting_time;   // Total time waiting
};

int main() {
    // --- 1. INPUT SECTION ---
    int num_processes;

    cout << "------------------------------------------\n";
    cout << "   SRTF Scheduling (Preemptive)           \n";
    cout << "------------------------------------------\n";
    
    cout << "Enter the total number of processes: ";
    cin >> num_processes;

    vector<Process> processes(num_processes);

    cout << "\n--- Enter Process Details ---\n";
    for (int i = 0; i < num_processes; i++) {
        processes[i].id = i + 1;
        cout << "[Process " << i + 1 << "]\n";
        cout << "   Arrival Time: ";
        cin >> processes[i].arrival_time;
        cout << "   Burst Time:   ";
        cin >> processes[i].burst_time;
        // Initialize remaining_time equal to the original burst_time
        processes[i].remaining_time = processes[i].burst_time; 
        cout << endl;
    }

    // --- 2. LOGIC SECTION (SRTF ALGORITHM) ---
    
    int current_time = 0;
    int completed_count = 0;
    
    // We don't need 'is_completed' array because we check 'remaining_time > 0'

    while (completed_count < num_processes) {
        
        // Step A: Find the Shortest Job available at this exact second
        int shortest_job_idx = -1;
        int min_remaining_time = INT_MAX; // Use a high number to start comparison

        for (int i = 0; i < num_processes; i++) {
            // Check if Arrived AND Not Finished
            if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                
                // Compare Remaining Times
                if (processes[i].remaining_time < min_remaining_time) {
                    min_remaining_time = processes[i].remaining_time;
                    shortest_job_idx = i;
                }
                // Tie-Breaker: If remaining times are equal, pick the one who arrived earlier
                else if (processes[i].remaining_time == min_remaining_time) {
                    if (processes[i].arrival_time < processes[shortest_job_idx].arrival_time) {
                        shortest_job_idx = i;
                    }
                }
            }
        }

        // Step B: Execution Logic
        if (shortest_job_idx != -1) {
            // Create a Reference nickname 'p' for the winner
            Process& p = processes[shortest_job_idx];

            // Execute for ONE time unit
            p.remaining_time--;
            current_time++;

            // Step C: Check if it just finished
            if (p.remaining_time == 0) {
                completed_count++;
                p.completion_time = current_time;
                p.turn_around_time = p.completion_time - p.arrival_time;
                p.waiting_time = p.turn_around_time - p.burst_time;
            }
        } 
        else {
            // No process is available yet (Idle CPU)
            current_time++;
        }
    }

    // --- 3. OUTPUT SECTION (PRINT TABLE) ---
    
    const int width = 14; 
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
    
    cout << fixed << setprecision(2);
    cout << "\nAverage Waiting Time:    " << (total_wt / num_processes) << endl;
    cout << "Average Turnaround Time: " << (total_tat / num_processes) << endl;

    return 0;
}