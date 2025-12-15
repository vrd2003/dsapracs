#include <iostream>
using namespace std;

#define MAX 20
#define INF 9999

// Function to find vertex with minimum distance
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

// Dijkstra's Algorithm
void dijkstra(int adj[MAX][MAX], int n, int src, int dest) {
    int dist[MAX], visited[MAX], parent[MAX];

    // Initialize
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    dist[src] = 0;

    // Relax edges n-1 times
    for (int count = 0; count < n - 1; count++) {

        int u = minDistance(dist, visited, n);
        if (u == -1) break;

        visited[u] = 1;

        // Check neighbours
        for (int v = 0; v < n; v++) {
            if (!visited[v] && adj[u][v] != 0 && adj[u][v] < INF) {
                if (dist[u] + adj[u][v] < dist[v]) {
                    dist[v] = dist[u] + adj[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    // Print shortest distance
    cout << "\nShortest distance from " << src
         << " to " << dest << " = " << dist[dest] << endl;

    // Print path
    cout << "Path: ";
    int path[MAX], idx = 0, curr = dest;

    while (curr != -1) {
        path[idx++] = curr;
        curr = parent[curr];
    }

    for (int i = idx - 1; i >= 0; i--) {
        cout << path[i];
        if (i > 0) cout << " -> ";
    }

    cout << endl;
}


// Main Function 
int main() {
    int adj[MAX][MAX];
    int n;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "\nEnter Adjacency Matrix (0 = no edge):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> adj[i][j];
            if (i == j)
                adj[i][j] = 0; // diagonal = 0
            if (adj[i][j] == 0 && i != j)
                adj[i][j] = INF; // no edge = INF
        }
    }

    int src, dest;
    cout << "\nEnter source vertex: ";
    cin >> src;
    cout << "Enter destination vertex: ";
    cin >> dest;

    dijkstra(adj, n, src, dest);

    return 0;
}
