#include <iostream>
using namespace std;

#define MAX 30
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

// Add edge in adjacency list
void addEdge(Node* adj[], int u, int v, int w) {
    Node* t = new Node;
    t->vertex = v;
    t->weight = w;
    t->next = adj[u];
    adj[u] = t;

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

// Extract edges from adjacency list
int extractEdges(Node* adj[], int n, Edge edges[]) {
    int k = 0;

    for (int u = 0; u < n; u++) {
        Node* p = adj[u];

        while (p != NULL) {
            int v = p->vertex;
            int w = p->weight;

            // Store each undirected edge only once (u < v)
            if (u < v) {
                edges[k].u = u;
                edges[k].v = v;
                edges[k].w = w;
                k++;
            }
            p = p->next;
        }
    }
    return k; // number of edges extracted
}

// Sort edges by weight 
void sortEdges(Edge edges[], int m) {
    for (int i = 0; i < m - 1; i++) {
        for (int j = 0; j < m - i - 1; j++) {
            if (edges[j].w > edges[j + 1].w) {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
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
    int xroot = findSet(parent, x);
    int yroot = findSet(parent, y);
    parent[yroot] = xroot;
}


// Kruskal Algorithm
void kruskal(Node* adj[], int n) {
    Edge edges[MAX];
    Edge result[MAX];
    int parent[MAX];

    // Extract all edges from adjacency list
    int m = extractEdges(adj, n, edges);

    // Sort edges by weight
    sortEdges(edges, m);

    // Initialize disjoint sets
    for (int i = 0; i < n; i++)
        parent[i] = i;

    int e = 0; // result index
    int i = 0; // edges index

    cout << "\nEdges considered (sorted by weight):\n";
    for (int x = 0; x < m; x++)
        cout << edges[x].u << " - " << edges[x].v << " (w=" << edges[x].w << ")\n";

    // Build MST
    while (e < n - 1 && i < m) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;

        int set_u = findSet(parent, u);
        int set_v = findSet(parent, v);

        if (set_u != set_v) {
            result[e] = edges[i];
            e++;
            unionSet(parent, set_u, set_v);
        }
        i++;
    }

    // Print MST
    cout << "\nMinimum Spanning Tree (Kruskal):\n";
    int total = 0;

    for (int j = 0; j < e; j++) {
        cout << result[j].u << " - " << result[j].v << " (Weight = " << result[j].w << ")\n";
        total += result[j].w;
    }

    cout << "\nTotal Minimum Cost = " << total << endl;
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
