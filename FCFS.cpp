#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int at[n], bt[n], wt[n], tat[n], ct[n];

    cout << "Enter Arrival Time and Burst Time:\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << i+1 << " AT BT: ";
        cin >> at[i] >> bt[i];
    }

    // Sort by Arrival Time
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if(at[i] > at[j]) {
                swap(at[i], at[j]);
                swap(bt[i], bt[j]);
            }
        }
    }

    // Completion Time
    ct[0] = at[0] + bt[0];
    for(int i = 1; i < n; i++) {
        if(ct[i-1] < at[i])
            ct[i] = at[i] + bt[i];
        else
            ct[i] = ct[i-1] + bt[i];
    }

    // Turnaround Time & Waiting Time
    for(int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
    }

    float avg_wt = 0, avg_tat = 0;

    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

    for(int i = 0; i < n; i++) {
        avg_wt += wt[i];
        avg_tat += tat[i];

        cout << "P" << i+1 << "\t" << at[i] << "\t"
             << bt[i] << "\t" << ct[i] << "\t"
             << tat[i] << "\t" << wt[i] << endl;
    }

    cout << "\nAverage Waiting Time: " << avg_wt/n;
    cout << "\nAverage Turnaround Time: " << avg_tat/n;

    return 0;
}