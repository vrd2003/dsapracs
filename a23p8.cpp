//Write a program to input marks of n students Sort the marks in ascending order using the Quick Sort algorithm without using built-in library functions and analyse the sorting algorithm pass by pass. Find the minimum and maximum marks using Divide and Conquer (recursively). 

#include <iostream>
#include <climits>
using namespace std;

// Display Array
void display(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

// DIVIDE & CONQUER (Finding Min & Max)
void findMinMax(int arr[], int low, int high, int &minVal, int &maxVal) {
    // Base Case: Only one element
    if (low == high) {
        if (arr[low] < minVal) minVal = arr[low];
        if (arr[low] > maxVal) maxVal = arr[low];
        return;
    }

    // Two elements case
    if (high == low + 1) {
        if (arr[low] < arr[high]) {
            if (arr[low] < minVal) minVal = arr[low];
            if (arr[high] > maxVal) maxVal = arr[high];
        } else {
            if (arr[high] < minVal) minVal = arr[high];
            if (arr[low] > maxVal) maxVal = arr[low];
        }
        return;
    }

    // Divide
    int mid = (low + high) / 2;

    // Conquer
    findMinMax(arr, low, mid, minVal, maxVal);
    findMinMax(arr, mid + 1, high, minVal, maxVal);
}

// QUICK SORT PARTITION
int partitionArray(int arr[], int low, int high, int pass) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);

    // Show pass-by-pass output
    cout << "Pass " << pass << ": ";
    display(arr, high + 1);

    return i + 1;
}

// QUICK SORT 
void quickSort(int arr[], int low, int high, int &pass) {
    if (low < high) {
        int p = partitionArray(arr, low, high, pass);
        pass++;

        quickSort(arr, low, p - 1, pass);
        quickSort(arr, p + 1, high, pass);
    }
}

// MAIN FUNCTION
int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    int arr[n];
    cout << "Enter marks of " << n << " students:\n";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cout << "\n*** Quick Sort ***\n";
    int pass = 1;
    quickSort(arr, 0, n - 1, pass);

    cout << "\nSorted Marks (Ascending): ";
    display(arr, n);

    // Find Min and Max using Divide and Conquer
    int minVal = INT_MAX, maxVal = INT_MIN;
    findMinMax(arr, 0, n - 1, minVal, maxVal);

    cout << "\nMinimum Marks = " << minVal << endl;
    cout << "Maximum Marks = " << maxVal << endl;

    return 0;
}
