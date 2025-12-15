#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    string year;
    string div;
    int roll;
};

// Function to search student in array using Linear Search
void searchStudent(Student arr[], int n) {
    string targetName = "XYZ";
    string targetYear = "SY";
    string targetDiv  = "X";
    int targetRoll    = 17;

    for (int i = 0; i < n; i++) {
        if (arr[i].name == targetName &&
            arr[i].year == targetYear &&
            arr[i].div == targetDiv &&
            arr[i].roll == targetRoll)
        {
            cout << "\nStudent Found at position: " << (i + 1) << endl;
            cout << "Name: "       << arr[i].name << endl;
            cout << "Year: "       << arr[i].year << endl;
            cout << "Division: "   << arr[i].div  << endl;
            cout << "Roll No: "    << arr[i].roll << endl;
            return;
        }
    }

    cout << "\nStudent NOT Found.\n";
}

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    Student arr[n];

    cout << "\nEnter student details:\n";
    for (int i = 0; i < n; i++) {
        cout << "\nStudent " << i + 1 << ":\n";
        cout << "Name: ";
        cin >> arr[i].name;
        cout << "Year (SY/TY/BE): ";
        cin >> arr[i].year;
        cout << "Division: ";
        cin >> arr[i].div;
        cout << "Roll No: ";
        cin >> arr[i].roll;
    }

    // Search target student
    searchStudent(arr, n);

    return 0;
}
