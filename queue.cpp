#include <iostream>
#include <queue> 
using namespace std;

int main() {
    queue<int> ready_queue;

    cout << "Processes arriving...\n";
    ready_queue.push(101); 
    ready_queue.push(102); 
    ready_queue.push(103); 

    cout << "\nStarting CPU Processing...\n";

    while (!ready_queue.empty()) {
        
        // A. See who is next
        int current_process = ready_queue.front();
        //fifo
        // B. REMOVE them from the line (Crucial Step!)
        ready_queue.pop();  // <--- THIS WAS THE FIX

        // C. Do the work
        cout << "CPU is currently running Process: " << current_process << endl;
    }

    cout << "\nAll processes finished!";
    return 0;
}