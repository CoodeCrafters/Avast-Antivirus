#include <stdio.h>

void swapInt(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void sortByProfit(int id[], int deadline[], int profit[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (profit[j] < profit[j + 1]) {
                swapInt(&profit[j], &profit[j + 1]);
                swapInt(&deadline[j], &deadline[j + 1]);
                swapInt(&id[j], &id[j + 1]);
            }
        }
    }
}

int main() {
    int n, i, j;

    printf("Enter number of jobs: ");
    scanf("%d", &n);

    int id[n], deadline[n], profit[n];

    printf("Enter deadline and profit of each job:\n");
    for (i = 0; i < n; i++) {
        id[i] = i + 1;
        printf("Job %d: ", i + 1);
        scanf("%d %d", &deadline[i], &profit[i]);
    }

    int maxDeadline = 0;
    for (i = 0; i < n; i++)
        if (deadline[i] > maxDeadline)
            maxDeadline = deadline[i];

    sortByProfit(id, deadline, profit, n);

    int slot[maxDeadline + 1];
    for (i = 0; i <= maxDeadline; i++)
        slot[i] = 0;

    int totalProfit = 0;
    int scheduledCount = 0;
    int scheduledId[maxDeadline];

    for (i = 0; i < n; i++) {
        for (j = deadline[i]; j >= 1; j--) {
            if (slot[j] == 0) {
                slot[j] = 1;
                totalProfit += profit[i];
                scheduledId[scheduledCount++] = id[i];
                break;
            }
        }
    }

    printf("\nJobs sorted by profit (descending):\n");
    printf("Job\tDeadline\tProfit\n");
    for (i = 0; i < n; i++)
        printf("%d\t%d\t\t%d\n", id[i], deadline[i], profit[i]);

    printf("\nScheduled jobs: ");
    for (i = 0; i < scheduledCount; i++)
        printf("J%d ", scheduledId[i]);
    printf("\n");

    printf("Total profit = %d\n", totalProfit);

    return 0;
}