#include <stdio.h>
#include <limits.h>

#define MAX 12
#define INF 999999

int n;
int dist[MAX][MAX];

int min(int a, int b) {
    return (a < b) ? a : b;
}

long long bruteCalls = 0;

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void permute(int arr[], int l, int r, int *bestCost, int bestPath[]) {
    int i;
    if (l == r) {
        bruteCalls++;
        int cost = 0;
        int prev = 0;
        for (i = 0; i < r; i++) {
            cost += dist[prev][arr[i]];
            prev = arr[i];
        }
        cost += dist[prev][0];

        if (cost < *bestCost) {
            *bestCost = cost;
            for (i = 0; i < r; i++)
                bestPath[i] = arr[i];
        }
        return;
    }
    for (i = l; i <= r; i++) {
        swap(&arr[l], &arr[i]);
        permute(arr, l + 1, r, bestCost, bestPath);
        swap(&arr[l], &arr[i]);
    }
}

int bruteForceTSP(int bestPath[]) {
    int cities[MAX];
    int i;
    for (i = 1; i < n; i++)
        cities[i - 1] = i;

    int bestCost = INF;
    bruteCalls = 0;
    permute(cities, 0, n - 2, &bestCost, bestPath);
    return bestCost;
}

int dp[1 << MAX][MAX];
int parent[1 << MAX][MAX];
long long dpCalls = 0;

int dpTSP(int bestPath[]) {
    int i, u, v, mask;
    int totalStates = 1 << n;

    for (i = 0; i < totalStates; i++)
        for (u = 0; u < n; u++) {
            dp[i][u] = INF;
            parent[i][u] = -1;
        }

    dp[1][0] = 0;
    dpCalls = 0;

    for (mask = 1; mask < totalStates; mask++) {
        for (u = 0; u < n; u++) {
            if (!(mask & (1 << u))) continue;
            if (dp[mask][u] == INF) continue;

            for (v = 0; v < n; v++) {
                if (mask & (1 << v)) continue;
                if (dist[u][v] == 0 && u != v) continue;

                dpCalls++;
                int newMask = mask | (1 << v);
                int newCost = dp[mask][u] + dist[u][v];

                if (newCost < dp[newMask][v]) {
                    dp[newMask][v] = newCost;
                    parent[newMask][v] = u;
                }
            }
        }
    }

    int fullMask = (1 << n) - 1;
    int minCost = INF, lastCity = -1;
    for (i = 1; i < n; i++) {
        if (dp[fullMask][i] != INF && dist[i][0] != 0) {
            int cost = dp[fullMask][i] + dist[i][0];
            if (cost < minCost) {
                minCost = cost;
                lastCity = i;
            }
        }
    }

    if (lastCity == -1) return INF;

    int path[MAX], pathLen = 0;
    mask = fullMask;
    int cur = lastCity;
    while (cur != -1) {
        path[pathLen++] = cur;
        int prev = parent[mask][cur];
        mask = mask ^ (1 << cur);
        cur = prev;
    }
    for (i = 0; i < pathLen; i++)
        bestPath[pathLen - 1 - i] = path[i];

    return minCost;
}

long long factorial(int k) {
    long long f = 1;
    for (int i = 2; i <= k; i++) f *= i;
    return f;
}

int main() {
    int i, j;

    printf("Enter number of cities: ");
    scanf("%d", &n);

    printf("Enter distance matrix (%d x %d):\n", n, n);
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &dist[i][j]);

    int pathBF[MAX], pathDP[MAX];

    int costBF = bruteForceTSP(pathBF);
    int costDP = dpTSP(pathDP);

    printf("\nBRUTE FORCE\n");
    printf("Tour: 0");
    for (i = 0; i < n - 1; i++)
        printf(" -> %d", pathBF[i]);
    printf(" -> 0\n");
    printf("Cost = %d\n", costBF);
    printf("Permutations tried = %lld\n", bruteCalls);
    printf("Theoretical permutations = (n-1)! = %lld\n", factorial(n - 1));

    printf("\nDYNAMIC PROGRAMMING\n");
    printf("Tour: 0");
    for (i = 0; i < n - 1; i++)
        printf(" -> %d", pathDP[i]);
    printf(" -> 0\n");
    printf("Cost = %d\n", costDP);
    printf("Transitions = %lld\n", dpCalls);
    printf("Theoretical states = n * 2^n = %d\n", n * (1 << n));

    printf("\nCOMPARISON\n");
    printf("Brute calls / DP calls = %.2f\n",
           (double)bruteCalls / (dpCalls > 0 ? dpCalls : 1));
    printf("Both found same cost? %s\n",
           (costBF == costDP) ? "YES" : "NO");

    return 0;
}