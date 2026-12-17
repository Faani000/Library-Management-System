#include "LmsModules.h"
#include <iostream>

using namespace std;

void runLab03Queue(BookRequestQueue& queue) {
    int choice;
    do {
        cout << "\n--- Module 3: Book Request Queue (FIFO) ---\n"
             << "1. Add Request (EnQueue)\n2. Serve Next Request (DeQueue)\n"
             << "3. Display All Requests\n4. Check IsEmpty\n5. Check IsNotEmpty\n6. Back\n";
        choice = lmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1: {
            int sID = lmsReadInt("Student ID: ");
            string sName = lmsReadLine("Student Name: ");
            int bID = lmsReadInt("Book ID: ");
            string bTitle = lmsReadLine("Book Title: ");
            if (sID > 0 && bID > 0) {
                queue.EnQueue(new BookRequestNode(sID, sName, bID, bTitle));
                cout << "Request added to queue.\n";
            } else {
                cout << "IDs must be positive.\n";
            }
            break;
        }
        case 2: {
            BookRequestNode* req = queue.DeQueue();
            if (req != nullptr) {
                cout << "Served Student: " << req->studentName
                     << " -> Book: " << req->bookTitle << "\n";
                delete req;
            } else {
                cout << "No requests in queue.\n";
            }
            break;
        }
        case 3:
            queue.PrintQueue();
            break;
        case 4:
            cout << (queue.IsEmpty() ? "Queue is EMPTY.\n" : "Queue is NOT empty.\n");
            break;
        case 5:
            cout << (queue.IsNotEmpty() ? "Queue is NOT empty.\n" : "Queue is EMPTY.\n");
            break;
        case 6:
            break;
        default:
            cout << "Select 1 to 6.\n";
        }
    } while (choice != 6);
}
