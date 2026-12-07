#include <stdio.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

void solveKnapsack(int n, int weight[], int value[], int W) {
    int dp[n + 1][W + 1];
    int i, w;

    for (i = 0; i <= n; i++) {
        for (w = 0; w <= W; w++) {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (weight[i - 1] <= w)
                dp[i][w] = max(value[i - 1] + dp[i - 1][w - weight[i - 1]],
                               dp[i - 1][w]);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    printf("Capacity = %-5d : Max Value = %-5d | Items: ", W, dp[n][W]);

    int totalWeight = 0;
    w = W;
    for (i = n; i > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            printf("%d ", i);
            totalWeight += weight[i - 1];
            w -= weight[i - 1];
        }
    }
    printf("| Total Weight = %d\n", totalWeight);
}

int main() {
    int t, tc, n, i, j;

    printf("Enter number of test cases: ");
    scanf("%d", &t);

    for (tc = 1; tc <= t; tc++) {
        printf("\n--- Test Case %d ---\n", tc);

        printf("Enter number of items: ");
        scanf("%d", &n);

        int weight[n], value[n];

        printf("Enter weight and value of each item:\n");
        for (i = 0; i < n; i++) {
            printf("Item %d: ", i + 1);
            scanf("%d %d", &weight[i], &value[i]);
        }

        int numCap;
        printf("Enter number of capacities to test: ");
        scanf("%d", &numCap);

        int capacities[numCap];
        printf("Enter %d capacities: ", numCap);
        for (j = 0; j < numCap; j++)
            scanf("%d", &capacities[j]);

        printf("\nResults:\n");
        for (j = 0; j < numCap; j++)
            solveKnapsack(n, weight, value, capacities[j]);
    }

    return 0;
}