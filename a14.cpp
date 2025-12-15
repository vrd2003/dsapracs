//Develop a program to identify and efficiently store a sparse matrix using compact representation and perform basic operations like display and simple transpose. 
#include <iostream>
using namespace std;

#define MAX 100   // maximum non-zero elements (change if needed)
#define N 10      // maximum rows/cols for original matrix

// Display sparse matrix in normal form (triple)
void displaySparse(int sp[MAX][3]) {
    int t = sp[0][2]; // number of non-zero elements
    cout << "\nRow\tCol\tVal\n";
    for (int i = 0; i <= t; i++) {
        cout << sp[i][0] << "\t" << sp[i][1] << "\t" << sp[i][2] << endl;
    }
}

// Convert normal matrix to sparse (triple form)
void createSparse(int a[N][N], int m, int n, int sp[MAX][3]) {
    int k = 0; // count of non-zero elements

    // scan original matrix
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (a[i][j] != 0) {
                k++;
                sp[k][0] = i;       // row index
                sp[k][1] = j;       // col index
                sp[k][2] = a[i][j]; // value
            }
        }
    }

    // header row
    sp[0][0] = m;   // total rows
    sp[0][1] = n;   // total cols
    sp[0][2] = k;   // total non-zero elements
}

// Simple transpose of sparse matrix (triple form)
void simpleTranspose(int sp[MAX][3], int tsp[MAX][3]) {
    int rows = sp[0][0];
    int cols = sp[0][1];
    int terms = sp[0][2];

    // header for transpose
    tsp[0][0] = cols;
    tsp[0][1] = rows;
    tsp[0][2] = terms;

    if (terms == 0) {
        return;
    }

    int k = 1;

    // For each column in original, scan all terms
    for (int col = 0; col < cols; col++) {
        for (int i = 1; i <= terms; i++) {
            if (sp[i][1] == col) {
                tsp[k][0] = sp[i][1]; // new row = old col
                tsp[k][1] = sp[i][0]; // new col = old row
                tsp[k][2] = sp[i][2]; // same value
                k++;
            }
        }
    }
}

int main() {
    int m, n;
    int a[N][N];
    int sp[MAX][3], tsp[MAX][3];

    cout << "Enter number of rows: ";
    cin >> m;
    cout << "Enter number of columns: ";
    cin >> n;

    cout << "Enter matrix elements (" << m << "x" << n << "):\n";
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> a[i][j];
        }
    }

    // Create sparse (normal form)
    createSparse(a, m, n, sp);

    cout << "\nSparse Matrix in Normal (Triple) Form:";
    displaySparse(sp);

    // Simple transpose of sparse
    simpleTranspose(sp, tsp);

    cout << "\nTranspose of Sparse Matrix (Normal Form):";
    displaySparse(tsp);

    return 0;
}
