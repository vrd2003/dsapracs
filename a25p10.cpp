//Write a program to arrange the list of employees as per the average of their height and weight by using Merge and Selection sorting method. Analyse their time complexities and conclude which algorithm will take less time to sort the list.

#include <iostream>
using namespace std;

struct Employee {
    string name;
    float height, weight;
    float avg;     // (height + weight) / 2
};

// Display employees
void display(Employee emp[], int n) {
    for (int i = 0; i < n; i++) {
        cout << emp[i].name 
             << " | Height: " << emp[i].height 
             << " | Weight: " << emp[i].weight
             << " | Avg: " << emp[i].avg << endl;
    }
    cout << endl;
}

// SELECTION SORT  (O(n²))
void selectionSort(Employee emp[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (emp[j].avg < emp[minIndex].avg)
                minIndex = j;
        }
        swap(emp[i], emp[minIndex]);
    }
}

// MERGE SORT (O(n log n))
void merge(Employee emp[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Employee L[n1], R[n2];

    for (int i = 0; i < n1; i++)
        L[i] = emp[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = emp[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i].avg <= R[j].avg)
            emp[k++] = L[i++];
        else
            emp[k++] = R[j++];
    }

    while (i < n1)
        emp[k++] = L[i++];

    while (j < n2)
        emp[k++] = R[j++];
}

void mergeSort(Employee emp[], int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;

        mergeSort(emp, left, mid);
        mergeSort(emp, mid + 1, right);
        merge(emp, left, mid, right);
    }
}

// MAIN PROGRAM
int main() {
    int n;

    cout << "Enter number of employees: ";
    cin >> n;

    Employee emp1[n], emp2[n];

    cout << "Enter employee details (Name Height Weight):\n";
    for (int i = 0; i < n; i++) {
        cin >> emp1[i].name >> emp1[i].height >> emp1[i].weight;
        emp1[i].avg = (emp1[i].height + emp1[i].weight) / 2.0;
        emp2[i] = emp1[i];  // copy for merge sort
    }

    cout << "\nOriginal Employee List:\n";
    display(emp1, n);

    // SELECTION SORT
    selectionSort(emp1, n);
    cout << "*** Selection Sort Result ***\n";
    display(emp1, n);

    // MERGE SORT
    mergeSort(emp2, 0, n - 1);
    cout << "*** Merge Sort Result ***\n";
    display(emp2, n);

    return 0;
}
