#include <iostream>
using namespace std;

#define MAX 50
#define INF 9999

// Node for adjacency list
struct Node {
    int vertex;
    int weight;
    Node* next;
};

// Edge structure
struct Edge {
    int u, v, w;
};

// Add undirected weighted edge to adjacency list
void addEdge(Node* adj[], int u, int v, int w) {
    Node* t = new Node;
    t->vertex = v;
    t->weight = w;
    t->next = adj[u];
    adj[u] = t;

    // Add reverse edge
    t = new Node;
    t->vertex = u;
    t->weight = w;
    t->next = adj[v];
    adj[v] = t;
}

// Display adjacency list
void displayGraph(Node* adj[], int n) {
    cout << "\nAdjacency List:\n";
    for (int i = 0; i < n; i++) {
        cout << i << " -> ";
        Node* p = adj[i];
        while (p != NULL) {
            cout << "(" << p->vertex << ", w=" << p->weight << ") ";
            p = p->next;
        }
        cout << endl;
    }
}

// Extract unique edges from adjacency list
int extractEdges(Node* adj[], int n, Edge edges[]) {
    int k = 0;

    for (int u = 0; u < n; u++) {
        Node* p = adj[u];
        while (p != NULL) {
            int v = p->vertex;
            int w = p->weight;

            if (u < v) {
                edges[k].u = u;
                edges[k].v = v;
                edges[k].w = w;
                k++;
            }
            p = p->next;
        }
    }
    return k;
}

// Bubble sort 
void sortEdges(Edge edges[], int m) {
    for (int i = 0; i < m - 1; i++) {
        for (int j = 0; j < m - i - 1; j++) {
            if (edges[j].w > edges[j + 1].w) {
                Edge t = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = t;
            }
        }
    }
}

// Find root
int findSet(int parent[], int i) {
    while (parent[i] != i)
        i = parent[i];
    return i;
}

// Union
void unionSet(int parent[], int x, int y) {
    int xr = findSet(parent, x);
    int yr = findSet(parent, y);
    parent[yr] = xr;
}

// Kruskal’s Algorithm
void kruskal(Node* adj[], int n) {
    Edge edges[MAX];
    Edge result[MAX];
    int parent[MAX];

    int m = extractEdges(adj, n, edges);
    sortEdges(edges, m);

    // Initialize disjoint sets
    for (int i = 0; i < n; i++)
        parent[i] = i;

    cout << "\nEdges (sorted by weight):\n";
    for (int i = 0; i < m; i++)
        cout << edges[i].u << " - " << edges[i].v << " (w=" << edges[i].w << ")\n";

    int e = 0;  // result edge index
    int i = 0;  // edges index
    int cost = 0;

    while (e < n - 1 && i < m) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;
        i++;

        int set_u = findSet(parent, u);
        int set_v = findSet(parent, v);

        if (set_u != set_v) {
            result[e].u = u;
            result[e].v = v;
            result[e].w = w;
            cost += w;
            e++;

            unionSet(parent, set_u, set_v);
        }
    }

    // Print MST
    cout << "\nMinimum Spanning Tree (Kruskal):\n";
    for (int j = 0; j < e; j++)
        cout << result[j].u << " - " << result[j].v << " (Weight = " << result[j].w << ")\n";

    cout << "\nTotal Minimum Cost = " << cost << endl;
}

// Main Program
int main() {
    Node* adj[MAX];
    int n, e;

    for (int i = 0; i < MAX; i++)
        adj[i] = NULL;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < e; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        addEdge(adj, u, v, w);
    }

    displayGraph(adj, n);
    kruskal(adj, n);

    return 0;
}
