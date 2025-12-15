//Implement matrix multiplication and analyse its performance using row-major vs column-major order access patterns to understand how memory layout affects cache performance. 
#include <iostream>
#include <vector>
#include <ctime>
using namespace std;

const int N = 300; // Matrix size

// Row-major access multiplication
void rowMajorMultiply(vector<vector<int>>& A, vector<vector<int>>& B, vector<vector<int>>& C) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int sum = 0;
            for (int k = 0; k < N; k++) {
                sum += A[i][k] * B[k][j]; // Good: row-major pattern
            }
            C[i][j] = sum;
        }
    }
}

// Column-major style access 
void columnMajorMultiply(vector<vector<int>>& A, vector<vector<int>>& B, vector<vector<int>>& C) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int sum = 0;
            for (int k = 0; k < N; k++) {
                sum += A[i][k] * B[j][k]; // Bad: column-wise access
            }
            C[i][j] = sum;
        }
    }
}

int main() {
    vector<vector<int>> A(N, vector<int>(N, 1));
    vector<vector<int>> B(N, vector<int>(N, 1));
    vector<vector<int>> C(N, vector<int>(N, 0));

    clock_t start, end;

    //Row-major timing
    start = clock();
    rowMajorMultiply(A, B, C);
    end = clock();
    double time_row = double(end - start) / CLOCKS_PER_SEC;

    //Column-major timing
    start = clock();
    columnMajorMultiply(A, B, C);
    end = clock();
    double time_col = double(end - start) / CLOCKS_PER_SEC;

    cout << "\nTime taken (Row-major)    : " << time_row << " seconds";
    cout << "\nTime taken (Column-major) : " << time_col << " seconds\n";

    return 0;
}
