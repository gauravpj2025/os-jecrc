#include <iostream>
#include <vector>
#include <queue>
using namespace std;
// program for round robin scheduling
struct Process
{
    int pid;
    int arrival_time;
    int burst_time;
};

int main()
{
    int x;
    cout << "Enter the number of process you want: ";
    cin >> x;

    vector<Process> arr(x); 
    // 1. FIX: Initialize remaining_time with size 'x' immediately
    vector<int> remaining_time(x); 

    for (int i = 0; i < x; i++)
    {
        arr[i].pid = i + 1;
        cout << "Enter Arrival Time for P" << i + 1 << ": ";
        cin >> arr[i].arrival_time;
        cout << "Enter Burst Time for P" << i + 1 << ":   ";
        cin >> arr[i].burst_time;
        
        // Copy burst to remaining
        remaining_time[i] = arr[i].burst_time; 
    }

    int current_time = 0;
    int completed = 0;
    int time_quantum = 2; // Example quantum

    // 2. FIX: Queue declaration (no size needed)
    queue<int> q; 
    
    // 3. TRACKING: We need to know who is already in queue to avoid duplicates
    vector<bool> in_queue(x, false);

    // --- STEP 1: INITIAL ARRIVALS (Time 0) ---
    for(int i=0; i<x; i++) {
        if(arr[i].arrival_time <= current_time && in_queue[i] == false) {
            q.push(i);
            in_queue[i] = true;
        }
    }

    // --- STEP 2: THE MAIN LOOP ---
    // Run while processes are still incomplete
    while (completed < x)
    {
        if(q.empty()) {
            // If queue is empty but processes aren't done, time jumps forward
            current_time++;
            // Check for arrivals at this new time
            for(int i=0; i<x; i++) {
                if(arr[i].arrival_time <= current_time && in_queue[i] == false) {
                    q.push(i);
                    in_queue[i] = true;
                }
            }
            continue;
        }

        // A. POP
        int i = q.front();
        q.pop();

        // B. EXECUTE (Calculate time jump)
        int time_to_run = min(time_quantum, remaining_time[i]);
        
        // Simulate the execution tick by tick to catch arrivals accurately
        // (Or you can do it via math, but loops are easier to understand)
        for(int t=0; t<time_to_run; t++) {
            current_time++;
            remaining_time[i]--;

            // C. CHECK NEW ARRIVALS (Every tick)
            for(int k=0; k<x; k++) {
                if(arr[k].arrival_time <= current_time && in_queue[k] == false && remaining_time[k] > 0) {
                    q.push(k);
                    in_queue[k] = true;
                }
            }
        }

        // D. RE-QUEUE or FINISH
        if (remaining_time[i] > 0) {
            q.push(i); // Not done? Go to back of line
        } else {
            completed++;
            cout << "Process P" << arr[i].pid << " finished at time " << current_time << endl;
        }
    }

    return 0;
}
