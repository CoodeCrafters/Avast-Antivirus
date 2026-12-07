#include <stdio.h>

#define MAX 100
#define INF 999999

int main() {
    int V, i, j;

    printf("Enter number of vertices: ");
    scanf("%d", &V);

    int graph[MAX][MAX];

    printf("Enter adjacency matrix (%d x %d), use 0 for no edge:\n", V, V);
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    int parent[MAX];
    int key[MAX];
    int inMST[MAX];
    int totalWeight = 0;

    for (i = 0; i < V; i++) {
        key[i] = INF;
        inMST[i] = 0;
        parent[i] = -1;
    }

    key[0] = 0;

    for (int count = 0; count < V - 1; count++) {
        int minKey = INF;
        int u = -1;

        for (i = 0; i < V; i++) {
            if (!inMST[i] && key[i] < minKey) {
                minKey = key[i];
                u = i;
            }
        }

        if (u == -1) {
            printf("\nGraph is disconnected. MST cannot be formed.\n");
            return 0;
        }

        inMST[u] = 1;

        for (j = 0; j < V; j++) {
            if (graph[u][j] != 0 && !inMST[j] && graph[u][j] < key[j]) {
                key[j] = graph[u][j];
                parent[j] = u;
            }
        }
    }

    printf("\nEdges in MST:\n");
    printf("Edge\tWeight\n");
    for (i = 1; i < V; i++) {
        printf("%d - %d\t%d\n", parent[i], i, graph[i][parent[i]]);
        totalWeight += graph[i][parent[i]];
    }

    printf("\nTotal weight of MST = %d\n", totalWeight);

    return 0;
}