#include <iostream>
#include <vector>
using namespace std;
void fcfs(const vector<int> &process, const vector<int> &bursttime, const vector<int> &arrivaltime);
void sjf(const vector<int> &process, const vector<int> &bursttime, const vector<int> &arrivaltime);
void roundrobin(const vector<int> &process, const vector<int> &bursttime, const vector<int> &arrivaltime);
void priorityscheduling(const vector<int> &process, const vector<int> &bursttime, const vector<int> &arrivaltime);
void bankersalgorithm(const vector<int> &process, const vector<int> &bursttime, const vector<int> &arrivaltime);

int main()
{
    // this is the program to implement first come first served
    int x, choice;
    // we just have to take a single number of process value x that's it the other values
    // like arrival time and burst will array will be of same size so that is why we are taking
    // only x as an input
    do
    {
        cout << "write the number of process you want " << endl;
        cin >> x;
        if(x<2){
            cout<<"process cannot beless then 2"<<endl;
            cout<<endl;
        }
    } while (x < 2);

    vector<int> process(x);
    vector<int> bursttime(x);
    vector<int> arrivaltime(x);

    cout << "please enter each process burst time" << endl;

    for (int i = 0; i < x; i++)
    {
        cout << "enter p" << "->" << (i + 1) << endl;
        cin >> bursttime[i];
    }
    cout << endl;

    cout << "please enter each process arrival time " << endl;

    for (int i = 0; i < x; i++)
    {
        cout << "enter p" << "->" << (i + 1) << endl;
        cin >> arrivaltime[i];
    }
    cout << endl;

    cout << "choose the type of scheduling you want to perform" << endl;
    cout << "1. First Come First Served (FCFS)\n";
    cout << "2. Shortest Job First (SJF)\n";
    cout << "3. Round Robin (RR)\n";
    cout << "4. Priority Scheduling\n";
    cout << "5. Deadlock Avoidance (Banker's Algorithm)\n";
    int restart = false;

    do
    {
        cout << "enter your choice" << endl;
        cin >> choice;
        switch (choice)
        {
        case 1:
            fcfs(process, bursttime, arrivaltime);
            break;
        case 2:
            sjf(process, bursttime, arrivaltime);
            break;
        case 3:
            roundrobin(process, bursttime, arrivaltime);
            break;
        case 4:
            priorityscheduling(process, bursttime, arrivaltime);
            break;
        case 5:
            bankersalgorithm(process, bursttime, arrivaltime);
            break;
        default:
            cout << "Invalid choice! Please select a valid option (1–5)." << endl;
            restart = true;
        }

    } while (restart);

    return 0;
}

// this is the place where all the funcions are defined
void fcfs(const vector<int> &process, const vector<int> &bursttime, const vector<int> &arrivaltime)
{
    cout << "\nFCFS function called (not implemented)." << endl;
}

void sjf(const vector<int> &process, const vector<int> &bursttime, const vector<int> &arrivaltime)
{
    cout << "\nSJF function called (not implemented)." << endl;
}

void roundrobin(const vector<int> &process, const vector<int> &bursttime, const vector<int> &arrivaltime)
{
    cout << "\nRound Robin function called (not implemented)." << endl;
}

void priorityscheduling(const vector<int> &process, const vector<int> &bursttime, const vector<int> &arrivaltime)
{
    cout << "\nPriority Scheduling function called (not implemented)." << endl;
}

void bankersalgorithm(const vector<int> &process, const vector<int> &bursttime, const vector<int> &arrivaltime)
{
    cout << "\nBanker's Algorithm function called (not implemented)." << endl;
}
