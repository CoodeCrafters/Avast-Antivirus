#include <stdio.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

void swapInt(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void swapDouble(double *a, double *b) {
    double t = *a;
    *a = *b;
    *b = t;
}

double fractionalKnapsack(int n, int weight[], int value[], int W) {
    double ratio[n];
    int i, j;

    for (i = 0; i < n; i++)
        ratio[i] = (double)value[i] / weight[i];

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (ratio[j] < ratio[j + 1]) {
                swapDouble(&ratio[j], &ratio[j + 1]);
                swapInt(&weight[j], &weight[j + 1]);
                swapInt(&value[j], &value[j + 1]);
            }
        }
    }

    double totalValue = 0.0;
    int remaining = W;

    printf("\nFractional Knapsack selections:\n");
    for (i = 0; i < n; i++) {
        if (remaining == 0) break;

        if (weight[i] <= remaining) {
            totalValue += value[i];
            remaining -= weight[i];
            printf("  Item %d: 100%% taken (weight %d, value %d)\n",
                   i + 1, weight[i], value[i]);
        } else {
            double fraction = (double)remaining / weight[i];
            totalValue += value[i] * fraction;
            printf("  Item %d: %.0f%% taken (weight %d, value %d)\n",
                   i + 1, fraction * 100, weight[i], value[i]);
            remaining = 0;
        }
    }

    return totalValue;
}

int zeroOneKnapsack(int n, int weight[], int value[], int W) {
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

    return dp[n][W];
}

int main() {
    int n, W, i;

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

    double fracResult = fractionalKnapsack(n, weight, value, W);

    int zeroOneResult = zeroOneKnapsack(n, weight, value, W);

    printf("\nFractional Knapsack max value = %.2f\n", fracResult);
    printf("0/1 Knapsack max value        = %d\n", zeroOneResult);

    return 0;
}