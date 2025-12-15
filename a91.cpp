#include <iostream>
using namespace std;

#define MAX 20

// Read graph and create matrix
void readGraph(int adj[MAX][MAX], int n, int e) {
    int u, v;

    // Initialize matrix with 0
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            adj[i][j] = 0;
        }
    }

    cout << "\nEnter " << e << " edges (u v):\n";
    for (int i = 0; i < e; i++) {
        cin >> u >> v;
        adj[u][v] = 1;
        adj[v][u] = 1; // undirected
    }
}

// Display adjacency matrix
void displayMatrix(int adj[MAX][MAX], int n) {
    cout << "\nAdjacency Matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << adj[i][j] << " ";
        }
        cout << endl;
    }
}

// BFS implementation
void BFS(int adj[MAX][MAX], int n, int start) {
    int queue[MAX];
    int visited[MAX];
    int front = 0, rear = -1;

    // Mark all unvisited
    for (int i = 0; i < n; i++)
        visited[i] = 0;

    visited[start] = 1;
    queue[++rear] = start;

    cout << "\nBFS Traversal: ";

    while (front <= rear) {
        int node = queue[front++];
        cout << node << " ";

        for (int i = 0; i < n; i++) {
            if (adj[node][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                queue[++rear] = i;
            }
        }
    }
    cout << endl;
}

// DFS implementation (non recursive)
void DFS(int adj[MAX][MAX], int n, int start) {
    int stack[MAX];
    int visited[MAX];
    int top = -1;

    // Mark all unvisited
    for (int i = 0; i < n; i++)
        visited[i] = 0;

    stack[++top] = start;

    cout << "\nDFS Traversal: ";

    while (top != -1) {
        int node = stack[top--];

        if (visited[node] == 0) {
            cout << node << " ";
            visited[node] = 1;

            // Push all adjacent vertices (reverse order)
            for (int i = n - 1; i >= 0; i--) {
                if (adj[node][i] == 1 && visited[i] == 0) {
                    stack[++top] = i;
                }
            }
        }
    }
    cout << endl;
}

// Main function
int main() {
    int adj[MAX][MAX];
    int n, e, start;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    readGraph(adj, n, e);
    displayMatrix(adj, n);

    cout << "\nEnter starting vertex for BFS and DFS: ";
    cin >> start;

    BFS(adj, n, start);
    DFS(adj, n, start);

    return 0;
}
