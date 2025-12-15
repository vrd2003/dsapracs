#include <iostream>
using namespace std;

#define MAX 30

// Node for adjacency list
struct Node {
    int vertex;
    Node* next;
};

// Add edge in adjacency list
void addEdge(Node* adj[], int u, int v) {
    Node* t = new Node;
    t->vertex = v;
    t->next = adj[u];
    adj[u] = t;

    // Undirected graph: add reverse edge
    t = new Node;
    t->vertex = u;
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
            cout << p->vertex << " ";
            p = p->next;
        }
        cout << endl;
    }
}

// BFS using array queue
void BFS(Node* adj[], int n, int start) {
    int visited[MAX];
    int queue[MAX];
    int front = 0, rear = -1;

    for (int i = 0; i < n; i++)
        visited[i] = 0;

    visited[start] = 1;
    queue[++rear] = start;

    cout << "\nBFS Traversal: ";

    while (front <= rear) {
        int u = queue[front++];

        cout << u << " ";

        Node* p = adj[u];
        while (p != NULL) {
            int v = p->vertex;
            if (!visited[v]) {
                visited[v] = 1;
                queue[++rear] = v;
            }
            p = p->next;
        }
    }
    cout << endl;
}

// DFS using array stack (non-recursive)
void DFS(Node* adj[], int n, int start) {
    int visited[MAX];
    int stack[MAX];
    int top = -1;

    for (int i = 0; i < n; i++)
        visited[i] = 0;

    stack[++top] = start;

    cout << "\nDFS Traversal: ";

    while (top != -1) {
        int u = stack[top--];

        if (!visited[u]) {
            cout << u << " ";
            visited[u] = 1;

            // Push all neighbors (reverse order for proper DFS)
            Node* p = adj[u];
            int temp[MAX], count = 0;

            while (p != NULL) {
                temp[count++] = p->vertex;
                p = p->next;
            }

            // Push in reverse to simulate stack correctly
            for (int i = count - 1; i >= 0; i--) {
                if (!visited[temp[i]])
                    stack[++top] = temp[i];
            }
        }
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

    cout << "Enter edges (u v):\n";
    for (int i = 0; i < e; i++) {
        int u, v;
        cin >> u >> v;
        addEdge(adj, u, v);
    }

    displayGraph(adj, n);

    int start;
    cout << "\nEnter starting vertex for BFS and DFS: ";
    cin >> start;

    BFS(adj, n, start);
    DFS(adj, n, start);

    return 0;
}
