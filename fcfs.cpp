#include <iostream>
#include <vector>
#include <string>
#include <iomanip> // Required for setw

using namespace std;

struct Process
{
    int pid;
    int arrival_time;
    int burst_time;
    int completion_time;
    int waiting_time;
    int turn_around_time;
};

int main()
{
    int x;
    cout << "Enter the number of process you want: ";
    cin >> x;

    vector<Process> arr(x); // this is the part where all the data will be stored and accessed
    cout << "\n--- Input Details ---\n";
    for (int i = 0; i < x; i++)
    {
        arr[i].pid = i + 1;
        cout << "Enter Arrival Time for P" << i + 1 << ": ";
        cin >> arr[i].arrival_time;
        cout << "Enter Burst Time for P" << i + 1 << ":   ";
        cin >> arr[i].burst_time;
        cout << endl;
    }

    // this is the section to print the tables
    cout << "the table formed is shown below";
    int columnwidth = 20;
    vector<string> headers = {"process id", "arrival time ", "burst time"};
    int column = headers.size();
    int rows = x;

    cout << "\n";

    // print the headers
    for (int i = 0; i < column; i++)
    {
        cout << left << setw(columnwidth) << headers[i];
    }
    cout << endl;
    // 3. Print Separator Line (Using your loop)
    // I used (column * columnWidth) so the line is exactly as long as the text
    for (int i = 0; i < column * columnwidth; i++)
    {
        cout << "-";
    }
    cout << endl;
    for (int i = 0; i < rows; i++)
    {
        cout << left << setw(columnwidth) << arr[i].pid;
        cout << left << setw(columnwidth) << arr[i].arrival_time;
        cout << left << setw(columnwidth) << arr[i].burst_time;
        cout << endl;
    }

    cout << "now calculating completion time , turn aroun time , waiting time , average TAT , average WT for each process by fcfs" << endl;
    cout << "performing bubble sort algorithm to apply fcfs" << endl;

    arr[0].completion_time = arr[0].burst_time;
    for (int i = 0; i < x; i++)
    {
        for (int j = 0; j < x - 1; j++)
        {

            if (arr[j].arrival_time > arr[j + 1].arrival_time)
            {
                swap(arr[j], arr[j + 1]);
            }

            else if (arr[j].arrival_time == arr[j + 1].arrival_time)
            {
                if (arr[j].burst_time > arr[j + 1].burst_time)
                {
                    swap(arr[j], arr[j + 1]);
                    // after this if the burst time are also equal then do nothing the process will execute accordingly
                }
            }
        }
    }
    int current_time = 0; // Keeps track of the CPU clock
    float avg_TAT = 0;
    float avg_wt = 0;
    for (int i = 0; i < x; i++)
    {
        // 1. Handle Idle Time (The Gap)
        // If current time is 2, but process arrives at 5, wait until 5.
        if (current_time < arr[i].arrival_time)
        {
            current_time = arr[i].arrival_time;
        }

        // 2. Execute Process
        current_time += arr[i].burst_time;

        // 3. Store Data
        arr[i].completion_time = current_time;
        arr[i].turn_around_time = arr[i].completion_time - arr[i].arrival_time;
        arr[i].waiting_time = arr[i].turn_around_time - arr[i].burst_time;
        avg_TAT = arr[i].turn_around_time + avg_TAT;
        avg_wt = arr[i].waiting_time + avg_wt;
    }
    avg_TAT = avg_TAT / x;
    avg_wt = avg_wt / x;
    //    Example: P1 finishes at 10. P2 arrives at 15.

    // Your Logic: Starts P2 at 10 (impossible, it hasn't arrived).

    // Fixed Logic: if (currentTime < arrival) currentTime = arrival;
    //  checks for the gap and jumps the clock forward.

    cout << "the new table formed is showed below" << endl;
    cout << endl;

    vector<string> headersnew = {"process id", "arrival time ", "burst time", "completion time", "turn around time", "waiting time", "average TAT", "average WT"};
    int columnNew = headersnew.size();
    for (int i = 0; i < columnNew; i++)
    {
        cout << left << setw(columnwidth) << headersnew[i];
    }
    cout << endl;
    // 3. Print Separator Line (Using your loop)
    // I used (column * columnWidth) so the line is exactly as long as the text
    for (int i = 0; i < column * columnwidth; i++)
    {
        cout << "-";
    }
    cout << endl;
    for (int i = 0; i < rows; i++)
    {
        cout << left << setw(columnwidth) << arr[i].pid;
        cout << left << setw(columnwidth) << arr[i].arrival_time;
        cout << left << setw(columnwidth) << arr[i].burst_time;
        cout << left << setw(columnwidth) << arr[i].completion_time;
        cout << left << setw(columnwidth) << arr[i].turn_around_time;
        cout << left << setw(columnwidth) << arr[i].waiting_time;
        cout << endl;
    }
    cout << "\n--- Averages ---\n";
    cout << "Average Turnaround Time: " << fixed << setprecision(2) << avg_TAT << endl;
    cout << "Average Waiting Time: " << fixed << setprecision(2) << avg_wt << endl;

    cout << "\n\n--- Gantt Chart ---\n";

    // Print Borders and ID
    for (int i = 0; i < x; i++)
        cout << "--------";
    cout << "\n";
    cout << "|";
    for (int i = 0; i < x; i++)
        cout << "  P" << arr[i].pid << "\t|";
    cout << "\n";
    for (int i = 0; i < x; i++)
        cout << "--------";
    cout << "\n";

    // Print Time
    int start_time = (arr[0].arrival_time > 0) ? arr[0].arrival_time : 0;
    cout << start_time << "\t";
    for (int i = 0; i < x; i++)
        cout << arr[i].completion_time << "\t";
    cout << "\n";
    return 0;
}