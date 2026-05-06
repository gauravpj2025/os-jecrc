#include <iostream>
#include <queue> // 1. You must include this header
using namespace std;

int main() {
    // 2. Declare the queue (holds integers, which are your Process IDs)
    queue<int> ready_queue;

    // --- STEP 1: Processes Arrive (Push) ---
    cout << "Processes arriving...\n";
    ready_queue.push(101); // Process 101 joins the line
    ready_queue.push(102); // Process 102 joins the line
    ready_queue.push(103); // Process 103 joins the line

    // --- STEP 2: Process the Line (Front & Pop) ---
    cout << "\nStarting CPU Processing...\n";

    // Keep running as long as the line is NOT empty
    while (!ready_queue.empty()) {
        
        // A. See who is next
        int current_process = ready_queue.front();
        
        // B. Rwue.pop(); 

        // C. Do the work
        cout << "CPU is currently running Process: " << current_process << endl;
    }

    cout << "\nAll processes finished!";
    return 0;
}