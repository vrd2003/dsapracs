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

// Add edge to adjacency list (undirected)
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

// Pick vertex with minimum distance
int minDistance(int dist[], int visited[], int n) {
    int min = INF, index = -1;

    for (int i = 0; i < n; i++) {
        if (!visited[i] && dist[i] <= min) {
            min = dist[i];
            index = i;
        }
    }
    return index;
}

// Dijkstra Algorithm
void dijkstra(Node* adj[], int n, int src, int dest) {
    int dist[MAX];
    int visited[MAX];
    int parent[MAX];

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    dist[src] = 0;

    // Main loop
    for (int c = 0; c < n - 1; c++) {

        int u = minDistance(dist, visited, n);
        if (u == -1) break;

        visited[u] = 1;

        Node* p = adj[u];
        while (p != NULL) {
            int v = p->vertex;
            int w = p->weight;

            if (!visited[v] && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
            }

            p = p->next;
        }
    }

    cout << "\nShortest distance from " << src << " to " << dest
         << " = " << dist[dest] << endl;

    // Show path
    int path[MAX], idx = 0;
    int cur = dest;

    while (cur != -1) {
        path[idx++] = cur;
        cur = parent[cur];
    }

    cout << "Path: ";
    for (int i = idx - 1; i >= 0; i--) {
        cout << path[i];
        if (i > 0) cout << " -> ";
    }
    cout << endl;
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

    int src, dest;
    cout << "\nEnter source vertex: ";
    cin >> src;
    cout << "Enter destination vertex: ";
    cin >> dest;

    dijkstra(adj, n, src, dest);

    return 0;
}
