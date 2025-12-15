//Develop a C++ program to store and manage an appointment 
// schedule for a single day. Appointments should be scheduled 
// randomly using a linked list. The system must define the start 
// time, end time, and specify the minimum and maximum 
// duration allowed for each appointment slot. 
// The program should include the following operations: 
// a) Display the list of currently available time slots. 
//  b) Book a new appointment within the defined time limits. 
//  c) Cancel an existing appointment after validating its time, 
// availability, and correctness. 
//  d) Sort the appointment list in order of appointment times. 
//  e) Sort the list based on appointment times using pointer 
// manipulation (without swapping data values). 

#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Appointment {
    int start;    // start time in minutes
    int end;      // end time in minutes
    Appointment* next;
};

// Convert minutes to HH:MM format
void printTime(int minutes) {
    int h = minutes / 60;
    int m = minutes % 60;
    printf("%02d:%02d", h, m);
}

// Insert node at end
Appointment* insertEnd(Appointment* head, int s, int e) {
    Appointment* temp = new Appointment{s, e, NULL};

    if (!head) return temp;

    Appointment* p = head;
    while (p->next) p = p->next;
    p->next = temp;
    return head;
}

// Display appointments
void display(Appointment* head) {
    if (!head) {
        cout << "No appointments scheduled.\n";
        return;
    }
    cout << "\n*** Scheduled Appointments ***\n";
    Appointment* p = head;
    while (p) {
        printTime(p->start);
        cout << " - ";
        printTime(p->end);
        cout << endl;
        p = p->next;
    }
}

// random slot conflict check
bool isConflict(Appointment* head, int s, int e) {
    Appointment* p = head;
    while (p) {
        if (!(e <= p->start || s >= p->end)) return true;
        p = p->next;
    }
    return false;
}

Appointment* generateRandomSlots(Appointment* head,
                                 int dayStart,
                                 int dayEnd,
                                 int minDur,
                                 int maxDur,
                                 int count) 
{
    int attempts = 0;

    while (count > 0 && attempts < 1000) {
        int dur = minDur + rand() % (maxDur - minDur + 1);
        int s = dayStart + rand() % (dayEnd - dayStart - dur);
        int e = s + dur;

        if (!isConflict(head, s, e)) {
            head = insertEnd(head, s, e);
            count--;
        }
        attempts++;
    }
    return head;
}

// book appointment
Appointment* bookAppointment(Appointment* head, int s, int e) {
    if (isConflict(head, s, e)) {
        cout << "Appointment conflicts with existing schedule!\n";
        return head;
    }
    cout << "Appointment booked successfully!\n";
    return insertEnd(head, s, e);
}

// cancel appointment
Appointment* cancelAppointment(Appointment* head, int s, int e) {
    if (!head) {
        cout << "No appointments to cancel.\n";
        return head;
    }

    Appointment* p = head;
    Appointment* prev = NULL;

    while (p) {
        if (p->start == s && p->end == e) {
            if (prev == NULL)
                head = p->next;
            else
                prev->next = p->next;

            delete p;
            cout << "Appointment cancelled.\n";
            return head;
        }
        prev = p;
        p = p->next;
    }

    cout << "Appointment not found.\n";
    return head;
}

// Sort by data swapping
void sortByTime(Appointment* head) {
    if (!head) return;

    for (Appointment* i = head; i->next; i = i->next) {
        for (Appointment* j = i->next; j; j = j->next) {
            if (i->start > j->start) {
                swap(i->start, j->start);
                swap(i->end, j->end);
            }
        }
    }
    cout << "Sorted (data swapping).\n";
}

// Sort using pointer manipulation
Appointment* sortByPointer(Appointment* head) {
    if (!head || !head->next) return head;

    Appointment* sorted = NULL;

    while (head) {
        Appointment* node = head;
        head = head->next;

        if (!sorted || node->start < sorted->start) {
            node->next = sorted;
            sorted = node;
        } else {
            Appointment* p = sorted;
            while (p->next && p->next->start < node->start)
                p = p->next;
            node->next = p->next;
            p->next = node;
        }
    }

    cout << "Sorted (pointer manipulation).\n";
    return sorted;
}

//Main Program
int main() {
    srand(time(0));

    Appointment* head = NULL;

    int dayStart = 9 * 60;   // 09:00
    int dayEnd   = 17 * 60;  // 17:00
    int minDur = 30;
    int maxDur = 90;

    head = generateRandomSlots(head, dayStart, dayEnd, minDur, maxDur, 3);

    int choice;
    while (true) {
        cout << "\n**** APPOINTMENT SCHEDULER ****\n";
        cout << "1. Display appointments\n";
        cout << "2. Book appointment\n";
        cout << "3. Cancel appointment\n";
        cout << "4. Sort by data swapping\n";
        cout << "5. Sort by pointer manipulation\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 0) break;

        int sH, sM, eH, eM;
        switch (choice) {
            case 1:
                display(head);
                break;

            case 2:
                cout << "Enter Start time (HH MM): ";
                cin >> sH >> sM;
                cout << "Enter End time (HH MM): ";
                cin >> eH >> eM;
                head = bookAppointment(head, sH*60+sM, eH*60+eM);
                break;

            case 3:
                cout << "Enter Start time (HH MM) to cancel: ";
                cin >> sH >> sM;
                cout << "Enter End time (HH MM): ";
                cin >> eH >> eM;
                head = cancelAppointment(head, sH*60+sM, eH*60+eM);
                break;

            case 4:
                sortByTime(head);
                break;

            case 5:
                head = sortByPointer(head);
                break;

            default:
                cout << "Invalid choice!\n";
        }
    }

    return 0;
}
