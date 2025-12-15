#include <iostream>
using namespace std;

#define MAX 20
#define INF 9999

// Node for adjacency list
struct Node {
    int vertex;
    int weight;
    Node* next;
};

// Insert edge in adjacency list
void addEdge(Node* adj[], int u, int v, int w) {
    Node* temp = new Node;
    temp->vertex = v;
    temp->weight = w;
    temp->next = adj[u];
    adj[u] = temp;

    // Since undirected graph, add both ways
    temp = new Node;
    temp->vertex = u;
    temp->weight = w;
    temp->next = adj[v];
    adj[v] = temp;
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

// Find vertex with minimum key value
int minKey(int key[], int mstSet[], int n) {
    int min = INF, min_index = -1;

    for (int v = 0; v < n; v++) {
        if (mstSet[v] == 0 && key[v] < min) {
            min = key[v];
            min_index = v;
        }
    }
    return min_index;
}

// Prim's Algorithm
void prim(Node* adj[], int n) {
    int parent[MAX];
    int key[MAX];
    int mstSet[MAX];

    for (int i = 0; i < n; i++) {
        key[i] = INF;
        mstSet[i] = 0;
    }

    key[0] = 0;       // Start from vertex 0
    parent[0] = -1;   // First node is root

    for (int count = 0; count < n - 1; count++) {
        int u = minKey(key, mstSet, n);
        mstSet[u] = 1;

        // Traverse adjacency list of u
        Node* p = adj[u];
        while (p != NULL) {
            int v = p->vertex;
            int w = p->weight;

            if (mstSet[v] == 0 && w < key[v]) {
                parent[v] = u;
                key[v] = w;
            }
            p = p->next;
        }
    }

    cout << "\nMinimum Spanning Tree (Prim's Algorithm):\n";
    int total = 0;
    for (int i = 1; i < n; i++) {
        cout << parent[i] << " - " << i << " (Weight = " << key[i] << ")\n";
        total += key[i];
    }
    cout << "\nTotal Minimum Cost = " << total << endl;
}


// Main Function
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

    prim(adj, n);

    return 0;
}
