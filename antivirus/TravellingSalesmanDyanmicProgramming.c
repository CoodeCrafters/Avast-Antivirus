#include <stdio.h>
#include <limits.h>

#define MAX 15
#define INF 999999

int n;
int dist[MAX][MAX];
int dp[1 << MAX][MAX];
int parent[1 << MAX][MAX];

int min(int a, int b) {
    return (a < b) ? a : b;
}

int main() {
    int i, j;

    printf("Enter number of cities: ");
    scanf("%d", &n);

    printf("Enter distance matrix (%d x %d):\n", n, n);
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &dist[i][j]);

    int totalStates = 1 << n;

    /* Initialize DP table */
    for (i = 0; i < totalStates; i++)
        for (j = 0; j < n; j++) {
            dp[i][j] = INF;
            parent[i][j] = -1;
        }

    /* Base case: start at city 0, only city 0 visited */
    dp[1][0] = 0;

    /* Fill DP table */
    for (int mask = 1; mask < totalStates; mask++) {
        for (int u = 0; u < n; u++) {
            if (!(mask & (1 << u))) continue;
            if (dp[mask][u] == INF) continue;

            for (int v = 0; v < n; v++) {
                if (mask & (1 << v)) continue;   /* already visited */
                if (dist[u][v] == 0 && u != v) continue; /* no path */

                int newMask = mask | (1 << v);
                int newCost = dp[mask][u] + dist[u][v];

                if (newCost < dp[newMask][v]) {
                    dp[newMask][v] = newCost;
                    parent[newMask][v] = u;
                }
            }
        }
    }

    /* Find minimum cost to visit all cities and return to 0 */
    int fullMask = (1 << n) - 1;
    int minCost = INF;
    int lastCity = -1;

    for (i = 1; i < n; i++) {
        if (dp[fullMask][i] != INF && dist[i][0] != 0) {
            int cost = dp[fullMask][i] + dist[i][0];
            if (cost < minCost) {
                minCost = cost;
                lastCity = i;
            }
        }
    }

    if (minCost == INF) {
        printf("\nNo complete tour exists.\n");
        return 0;
    }

    printf("\nMinimum tour cost = %d\n", minCost);

    /* Reconstruct path */
    int path[MAX];
    int pathLen = 0;
    int mask = fullMask;
    int cur = lastCity;

    while (cur != -1) {
        path[pathLen++] = cur;
        int prev = parent[mask][cur];
        mask = mask ^ (1 << cur);
        cur = prev;
    }

    printf("Tour: 0");
    for (i = pathLen - 1; i >= 0; i--)
        printf(" -> %d", path[i]);
    printf(" -> 0\n");

    return 0;
}