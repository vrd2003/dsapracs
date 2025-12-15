//WAP to implement Bubble sort and Quick Sort on a 1D array of Student structure (contains student_name, student_roll_no, total_marks), with key as student_roll_no. And count the number of swap performed by each method. 

#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int roll;
    int total_marks;
};

// Bubble Sort
int bubbleSort(Student arr[], int n) {
    int swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].roll > arr[j + 1].roll) {

                // swap
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;

                swaps++;
            }
        }
    }
    return swaps;
}

// Quick Sort
int quickSwaps = 0; // global counter for quick sort swaps

int partition(Student arr[], int low, int high) {
    int pivot = arr[high].roll;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j].roll < pivot) {
            i++;

            // swap
            Student temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            quickSwaps++;
        }
    }

    // final swap
    Student temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    quickSwaps++;

    return i + 1;
}

void quickSort(Student arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

// Display Students
void display(Student arr[], int n) {
    cout << "\nRoll\tName\tTotal Marks\n";
    for (int i = 0; i < n; i++) {
        cout << arr[i].roll << "\t" 
             << arr[i].name << "\t" 
             << arr[i].total_marks << endl;
    }
}

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    Student arr1[100], arr2[100];

    cout << "\nEnter student details:\n";
    for (int i = 0; i < n; i++) {
        cout << "\nStudent " << i + 1 << ":\n";
        cout << "Name: ";
        cin >> arr1[i].name;
        cout << "Roll No: ";
        cin >> arr1[i].roll;
        cout << "Total Marks: ";
        cin >> arr1[i].total_marks;

        arr2[i] = arr1[i]; // copy array for quick sort
    }

    // Bubble Sort
    int bubbleSwaps = bubbleSort(arr1, n);

    cout << "\n*** Bubble Sort Result ***";
    display(arr1, n);
    cout << "Total Bubble Sort Swaps = " << bubbleSwaps << endl;

    // Quick Sort
    quickSort(arr2, 0, n - 1);

    cout << "\n*** Quick Sort Result ***";
    display(arr2, n);
    cout << "Total Quick Sort Swaps = " << quickSwaps << endl;

    return 0;
}
