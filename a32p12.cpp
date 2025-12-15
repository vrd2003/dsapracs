// The ticket reservation system for Galaxy Multiplex is to be 
// implemented using a C++ program. The multiplex has 8 rows, 
// with 8 seats in each row. A doubly circular linked list will be used 
// to track the availability of seats in each row.Initially, assume that 
// some seats are randomly booked. An array will store head 
// pointers for each row’s linked list.The system should support the 
// following operations: 
// a) Display the current list of available seats. 
// b) Book one or more seats as per customer request. 
// c) Cancel an existing booking when requested.

#include <iostream>
using namespace std;

struct Seat {
    int seatNo;
    bool booked;       // 0 = available, 1 = booked
    Seat* next;
    Seat* prev;
};

class GalaxyMultiplex {
private:
    Seat* head[8];     // One head per row

public:
    GalaxyMultiplex() {
        // Create 8 row lists
        for (int r = 0; r < 8; r++) {
            head[r] = createRow();
        }
    }

    // Create a doubly circular linked list for one row (8 seats)
    Seat* createRow() {
        Seat* first = NULL;
        Seat* prev = NULL;

        for (int i = 1; i <= 8; i++) {
            Seat* temp = new Seat;
            temp->seatNo = i;
            temp->booked = (rand() % 4 == 0);  // randomly book some seats
            temp->next = temp->prev = NULL;

            if (first == NULL) {
                first = temp;
                prev = temp;
            } else {
                prev->next = temp;
                temp->prev = prev;
                prev = temp;
            }
        }

        // Make circular
        first->prev = prev;
        prev->next = first;

        return first;
    }

    // Display available seats for all rows
    void displayAvailable() {
        cout << "\n****** AVAILABLE SEATS ******\n";

        for (int r = 0; r < 8; r++) {
            cout << "Row " << r + 1 << ": ";
            Seat* p = head[r];

            bool allBooked = true;

            do {
                if (!p->booked) {
                    cout << p->seatNo << " ";
                    allBooked = false;
                }
                p = p->next;
            } while (p != head[r]);

            if (allBooked) cout << "No seats available";

            cout << endl;
        }
    }

    // Book seats
    void bookSeats(int row, int seat) {
        row--; // Convert to 0-index

        if (row < 0 || row >= 8 || seat < 1 || seat > 8) {
            cout << "Invalid row or seat number!\n";
            return;
        }

        Seat* p = head[row];

        // Locate seat
        do {
            if (p->seatNo == seat) break;
            p = p->next;
        } while (p != head[row]);

        if (p->booked) {
            cout << "Seat already booked!\n";
        } else {
            p->booked = true;
            cout << "Seat R" << row + 1 << "S" << seat << " booked successfully!\n";
        }
    }

    // Cancel Booking
    void cancelBooking(int row, int seat) {
        row--; // Convert to 0-index

        if (row < 0 || row >= 8 || seat < 1 || seat > 8) {
            cout << "Invalid row or seat number!\n";
            return;
        }

        Seat* p = head[row];

        // Locate seat
        do {
            if (p->seatNo == seat) break;
            p = p->next;
        } while (p != head[row]);

        if (!p->booked) {
            cout << "Seat was not booked!\n";
        } else {
            p->booked = false;
            cout << "Booking cancelled for R" << row + 1 << "S" << seat << endl;
        }
    }
};


//Main Function
int main() {
    GalaxyMultiplex g;
    int choice, row, seat;

    while (true) {
        cout << "\n****** Galaxy Multiplex Menu ******\n";
        cout << "1. Display Available Seats\n";
        cout << "2. Book a Seat\n";
        cout << "3. Cancel Booking\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                g.displayAvailable();
                break;

            case 2:
                cout << "Enter Row (1-8) and Seat (1-8): ";
                cin >> row >> seat;
                g.bookSeats(row, seat);
                break;

            case 3:
                cout << "Enter Row (1-8) and Seat (1-8): ";
                cin >> row >> seat;
                g.cancelBooking(row, seat);
                break;

            case 4:
                cout << "Thank you!\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
