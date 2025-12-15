#include <iostream>
using namespace std;

#define MAX 20
#define INF 9999

// Structure to store an edge
struct Edge {
    int u, v, w;
};

// Disjoint Set
int findSet(int parent[], int i) {
    while (parent[i] != i)
        i = parent[i];
    return i;
}

// Union of two sets
void unionSet(int parent[], int x, int y) {
    int xroot = findSet(parent, x);
    int yroot = findSet(parent, y);
    parent[yroot] = xroot;
}

// Kruskal's Algorithm
void kruskal(int adj[MAX][MAX], int n) {
    Edge edges[MAX * MAX];
    Edge result[MAX];
    int parent[MAX];
    int m = 0;   // number of edges extracted

    // Extract edges from the adjacency matrix
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {  // ensure undirected edges counted once
            if (adj[i][j] != 0 && adj[i][j] != INF) {
                edges[m].u = i;
                edges[m].v = j;
                edges[m].w = adj[i][j];
                m++;
            }
        }
    }

    // Sort edges by weight (Bubble Sort)
    for (int i = 0; i < m - 1; i++) {
        for (int j = 0; j < m - i - 1; j++) {
            if (edges[j].w > edges[j + 1].w) {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }

    // Create disjoint sets
    for (int i = 0; i < n; i++)
        parent[i] = i;

    int e = 0;   // result index
    int i = 0;   // edges index
    int totalCost = 0;

    cout << "\nEdges considered (sorted by weight):\n";
    for (int k = 0; k < m; k++)
        cout << edges[k].u << " - " << edges[k].v << " (Weight = " << edges[k].w << ")\n";

    // Kruskal’s main loop
    while (e < n - 1 && i < m) {
        Edge next = edges[i++];
        int x = findSet(parent, next.u);
        int y = findSet(parent, next.v);

        if (x != y) {
            result[e++] = next;
            totalCost += next.w;
            unionSet(parent, x, y);
        }
    }

    // Print MST
    cout << "\nMinimum Spanning Tree (Kruskal):\n";
    for (int k = 0; k < e; k++) {
        cout << result[k].u << " - " << result[k].v
             << " (Weight = " << result[k].w << ")\n";
    }

    cout << "\nTotal Minimum Cost = " << totalCost << endl;
}

// Main Function 
int main() {
    int adj[MAX][MAX];
    int n;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "\nEnter Adjacency Matrix (use 0 for no edge):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> adj[i][j];
            if (i == j) {
                adj[i][j] = 0;  // no self-loop
            }
            if (adj[i][j] == 0 && i != j){
                adj[i][j] = INF;       // mark missing edges as INF
            }
        }
    }

    kruskal(adj, n);

    return 0;
}
