#include <stdio.h>

int main() {
    int n;
    printf("Choose the number of processes you want (<10):\n");
    scanf("%d", &n);

    int p[n], cpu_burst[n], completion_time[n], waiting_time[n];

    for (int i = 0; i < n; i++) {
        printf("Enter process number for p%d:\n", i + 1);
        scanf("%d", &p[i]);
    }

    printf("Enter the CPU burst times:\n");
    for (int i = 0; i < n; i++) {
        printf("Enter CPU burst time for p%d:\n", i + 1);
        scanf("%d", &cpu_burst[i]);
    }

    printf("Enter the completion times:\n");
    for (int i = 0; i < n; i++) {
        printf("Enter the completion time for p%d:\n", i + 1);
        scanf("%d", &completion_time[i]);
    }

    printf("The waiting times are:\n");
    for (int i = 0; i < n; i++) {
        waiting_time[i] = completion_time[i] - cpu_burst[i];
        printf("The waiting time for p%d: %d\n", i + 1, waiting_time[i]);
    }

    printf("The table formed is given below:\n");
    printf("Process\tBurst\tCompletion\tWaiting\n");
    for (int i = 0; i < n; i++) {
        printf("p%d\t%d\t%d\t\t%d\n", p[i], cpu_burst[i], completion_time[i], waiting_time[i]);
    }

    return 0;
}

