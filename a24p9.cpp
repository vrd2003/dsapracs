//Write a program using Bubble sort algorithm, assign the roll nos. to the students of your class as per their previous years result. i.e. topper will be roll no. 1 and analyse the sorting algorithm pass by pass. 

#include <iostream>
using namespace std;

// Function to display student marks
void display(int marks[], int n) {
    for (int i = 0; i < n; i++)
        cout << marks[i] << " ";
    cout << endl;
}

int main() {
    int n;

    cout << "Enter number of students: ";
    cin >> n;

    int marks[n];

    cout << "Enter marks of " << n << " students:\n";
    for (int i = 0; i < n; i++)
        cin >> marks[i];

    cout << "\n*** Bubble Sort (Pass-by-Pass Analysis) ***\n";

    // Bubble Sort (Descending – highest marks first)
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {
            if (marks[j] < marks[j + 1]) {   // descending order
                int temp = marks[j];
                marks[j] = marks[j + 1];
                marks[j + 1] = temp;
                swapped = true;
            }
        }

        cout << "Pass " << i + 1 << ": ";
        display(marks, n);

        if (!swapped)
            break; // Optimization: stop if already sorted
    }

    cout << "\n*** Final Sorted Marks (Rank Wise) ***\n";
    display(marks, n);

    cout << "\n*** Assigned Roll Numbers ***\n";
    for (int i = 0; i < n; i++) {
        cout << "Roll No. " << (i + 1) << " -> Marks: " << marks[i] << endl;
    }

    return 0;
}
