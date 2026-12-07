#include <stdio.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

int main() {
    int n, W, i, w;

    printf("Enter number of items: ");
    scanf("%d", &n);

    int weight[n], value[n];

    printf("Enter weight and value of each item:\n");
    for (i = 0; i < n; i++) {
        printf("Item %d: ", i + 1);
        scanf("%d %d", &weight[i], &value[i]);
    }

    printf("Enter knapsack capacity: ");
    scanf("%d", &W);

    /* dp[i][w] = max value using first i items with capacity w */
    int dp[n + 1][W + 1];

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

    printf("\nMaximum value = %d\n", dp[n][W]);

    /* ---------- Backtrack to find selected items ---------- */
    printf("Selected items:\n");
    int totalWeight = 0;
    w = W;
    for (i = n; i > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            printf("  Item %d (weight = %d, value = %d)\n",
                   i, weight[i - 1], value[i - 1]);
            totalWeight += weight[i - 1];
            w -= weight[i - 1];
        }
    }

    printf("Total weight = %d\n", totalWeight);

    return 0;
}