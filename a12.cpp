//Write a program to construct and verify a magic square of order'n' (for both even & odd) such that all rows, columns, and diagonals sum to the same value. 

#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
using namespace std;

class MagicSquare {
private:
    int n;
    vector<vector<int>> square;
    int magicConstant;

    // Siamese method for odd order
    void constructOdd() {
        int i = 0, j = n / 2;
        
        for (int num = 1; num <= n * n; num++) {
            square[i][j] = num;
            
            int newi = (i - 1 + n) % n;
            int newj = (j + 1) % n;
            
            if (square[newi][newj] != 0) {
                i = (i + 1) % n;
            } else {
                i = newi;
                j = newj;
            }
        }
    }

    // Doubly even method (n divisible by 4)
    void constructDoublyEven() {
        int num = 1;
        
        // Fill sequentially
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                square[i][j] = num++;
            }
        }
        
        // Swap elements in diagonals of 4x4 sub-squares
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int block_i = i % 4;
                int block_j = j % 4;
                
                // Check if in diagonal of 4x4 block
                if ((block_i == block_j) || (block_i + block_j == 3)) {
                    square[i][j] = n * n + 1 - square[i][j];
                }
            }
        }
    }

    // Singly even method (n = 4k+2)
    void constructSinglyEven() {
        int halfN = n / 2;
        int subSquareSize = halfN;
        
        // Create odd order magic square for half size
        vector<vector<int>> subSquare(halfN, vector<int>(halfN, 0));
        MagicSquare sub(halfN);
        sub.construct();
        
        // Get the sub-square
        for (int i = 0; i < halfN; i++) {
            for (int j = 0; j < halfN; j++) {
                subSquare[i][j] = sub.square[i][j];
            }
        }
        
        // Fill four quadrants
        for (int i = 0; i < halfN; i++) {
            for (int j = 0; j < halfN; j++) {
                int val = subSquare[i][j];
                square[i][j] = val;                           // Top-left
                square[i + halfN][j + halfN] = val + 2 * halfN * halfN;  // Bottom-right
                square[i][j + halfN] = val + 3 * halfN * halfN;          // Top-right
                square[i + halfN][j] = val + halfN * halfN;              // Bottom-left
            }
        }
        
        // Swap elements for LUX pattern
        int k = (n - 2) / 4;
        
        // Left columns swap (L pattern)
        for (int i = 0; i < halfN; i++) {
            for (int j = 0; j < k; j++) {
                if (i != halfN / 2) {
                    swap(square[i][j], square[i + halfN][j]);
                }
            }
        }
        
        // Middle column swap (U pattern)
        swap(square[halfN / 2][0], square[n / 2][0]);
        swap(square[halfN / 2][k], square[n / 2][k]);
        
        // Right columns swap (X pattern)
        for (int i = 0; i < halfN; i++) {
            for (int j = n - k + 1; j < n; j++) {
                swap(square[i][j], square[i + halfN][j]);
            }
        }
    }

public:
    MagicSquare(int size) : n(size) {
        square.resize(n, vector<int>(n, 0));
        magicConstant = n * (n * n + 1) / 2;
    }

    void construct() {
        if (n < 3) {
            cout << "Magic square not possible for n < 3\n";
            return;
        }
        
        if (n % 2 == 1) {
            // Odd order
            constructOdd();
        } else if (n % 4 == 0) {
            // Doubly even (divisible by 4)
            constructDoublyEven();
        } else {
            // Singly even (n = 4k+2)
            constructSinglyEven();
        }
    }

    bool verify() {
        // Check all rows
        for (int i = 0; i < n; i++) {
            int sum = 0;
            for (int j = 0; j < n; j++) {
                sum += square[i][j];
            }
            if (sum != magicConstant) {
                cout << "Row " << i << " sum: " << sum << " (expected: " << magicConstant << ")\n";
                return false;
            }
        }

        // Check all columns
        for (int j = 0; j < n; j++) {
            int sum = 0;
            for (int i = 0; i < n; i++) {
                sum += square[i][j];
            }
            if (sum != magicConstant) {
                cout << "Column " << j << " sum: " << sum << " (expected: " << magicConstant << ")\n";
                return false;
            }
        }

        // Check main diagonal
        int sum = 0;
        for (int i = 0; i < n; i++) {
            sum += square[i][i];
        }
        if (sum != magicConstant) {
            cout << "Main diagonal sum: " << sum << " (expected: " << magicConstant << ")\n";
            return false;
        }

        // Check anti-diagonal
        sum = 0;
        for (int i = 0; i < n; i++) {
            sum += square[i][n - 1 - i];
        }
        if (sum != magicConstant) {
            cout << "Anti-diagonal sum: " << sum << " (expected: " << magicConstant << ")\n";
            return false;
        }

        return true;
    }

    void display() {
        cout << "\nMagic Square of order " << n << " (Magic Constant: " << magicConstant << "):\n";
        cout << string(n * 5 + 1, '-') << "\n";
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cout << setw(4) << square[i][j] << " ";
            }
            cout << "\n";
        }
        cout << string(n * 5 + 1, '-') << "\n";
    }

    friend class MagicSquare;
};

int main() {
    vector<int> testSizes = {3, 4, 5, 6, 7, 8};
    
    for (int size : testSizes) {
        MagicSquare ms(size);
        ms.construct();
        ms.display();
        
        if (ms.verify()) {
            cout << "Verification PASSED: All rows, columns, and diagonals sum correctly!\n";
        } else {
            cout << "Verification FAILED!\n";
        }
        cout << "\n" << string(50, '=') << "\n";
    }
    
    // Interactive mode
    cout << "\nEnter a custom size (or 0 to exit): ";
    int customSize;
    cin >> customSize;
    
    if (customSize >= 3) {
        MagicSquare ms(customSize);
        ms.construct();
        ms.display();
        
        if (ms.verify()) {
            cout << "Verification PASSED!\n";
        } else {
            cout << "Verification FAILED!\n";
        }
    }
    
    return 0;
}
