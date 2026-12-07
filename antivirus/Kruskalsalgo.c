#include <stdio.h>

#define MAX 100
#define INF 999999

struct Edge {
    int u, v, weight;
};

void swapEdges(struct Edge *a, struct Edge *b) {
    struct Edge t = *a;
    *a = *b;
    *b = t;
}

void sortEdges(struct Edge edges[], int E) {
    int i, j;
    for (i = 0; i < E - 1; i++) {
        for (j = 0; j < E - 1 - i; j++) {
            if (edges[j].weight > edges[j + 1].weight)
                swapEdges(&edges[j], &edges[j + 1]);
        }
    }
}

int find(int parent[], int x) {
    while (parent[x] != x)
        x = parent[x];
    return x;
}

void unionSets(int parent[], int rank[], int a, int b) {
    int rootA = find(parent, a);
    int rootB = find(parent, b);

    if (rootA == rootB) return;

    if (rank[rootA] < rank[rootB])
        parent[rootA] = rootB;
    else if (rank[rootA] > rank[rootB])
        parent[rootB] = rootA;
    else {
        parent[rootB] = rootA;
        rank[rootA]++;
    }
}

int main() {
    int V, E, i;

    printf("Enter number of vertices: ");
    scanf("%d", &V);

    printf("Enter number of edges: ");
    scanf("%d", &E);

    struct Edge edges[E];

    printf("Enter each edge as: u v weight\n");
    for (i = 0; i < E; i++) {
        printf("Edge %d: ", i + 1);
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].weight);
    }

    sortEdges(edges, E);

    int parent[MAX], rank[MAX];
    for (i = 0; i < V; i++) {
        parent[i] = i;
        rank[i] = 0;
    }

    struct Edge mst[MAX];
    int mstCount = 0;
    int totalWeight = 0;

    for (i = 0; i < E && mstCount < V - 1; i++) {
        int u = edges[i].u;
        int v = edges[i].v;

        if (find(parent, u) != find(parent, v)) {
            mst[mstCount++] = edges[i];
            totalWeight += edges[i].weight;
            unionSets(parent, rank, u, v);
        }
    }

    if (mstCount != V - 1) {
        printf("\nGraph is disconnected. MST cannot be formed.\n");
        return 0;
    }

    printf("\nEdges in MST:\n");
    printf("Edge\tWeight\n");
    for (i = 0; i < mstCount; i++)
        printf("%d - %d\t%d\n", mst[i].u, mst[i].v, mst[i].weight);

    printf("\nTotal weight of MST = %d\n", totalWeight);

    return 0;
}