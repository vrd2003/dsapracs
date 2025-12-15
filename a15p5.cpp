//Develop a program to compute the fast transpose of a sparse matrix using its compact (triplet) representation efficiently. 

#include <iostream>
using namespace std;

int main() {
    int rows, cols, n;
    cout << "Enter number of rows and columns of matrix: ";
    cin >> rows >> cols;

    cout << "Enter number of non-zero elements: ";
    cin >> n;

    int sp[100][3];     // original sparse matrix (triplets)
    int fastT[100][3];  // fast transpose result

    cout << "Enter sparse matrix in triplet form (row col value):\n";
    for (int i = 0; i < n; i++) {
        cin >> sp[i][0] >> sp[i][1] >> sp[i][2];
    }

    // Step 1: Set first row of fast transpose (metadata)
    fastT[0][0] = cols;   // rows become columns
    fastT[0][1] = rows;   // columns become rows
    fastT[0][2] = n;

    // Step 2: Count number of elements in each column of original matrix
    int count[100] = {0};
    for (int i = 0; i < n; i++) {
        count[ sp[i][1] ]++;
    }

    // Step 3: Find starting position for each column in transposed matrix
    int index[100];
    index[0] = 1;   // first position AFTER metadata row
    for (int i = 1; i < cols; i++) {
        index[i] = index[i - 1] + count[i - 1];
    }

    // Step 4: Insert elements at calculated positions
    for (int i = 0; i < n; i++) {
        int col = sp[i][1];
        int pos = index[col];

        fastT[pos][0] = sp[i][1];   // new row = old column
        fastT[pos][1] = sp[i][0];   // new col = old row
        fastT[pos][2] = sp[i][2];

        index[col]++;   // next free slot for this column
    }

    // Output result
    cout << "\nFast Transpose (Triplet Representation):\n";
    cout << "Row  Col  Value\n";
    cout << fastT[0][0] << "    " << fastT[0][1] << "    " << fastT[0][2] << "\n";

    for (int i = 1; i <= n; i++) {
        cout << fastT[i][0] << "      "
             << fastT[i][1] << "      "
             << fastT[i][2] << "\n";
    }

    return 0;
}
