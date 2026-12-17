#include "LmsModules.h"
#include <iostream>

using namespace std;

void runLab04PriorityQueue(PriorityBookQueue& pq) {
    int choice;
    do {
        cout << "\n--- Module 4: Urgent Book Request Priority Queue ---\n"
             << "1. Add Priority Request (1=Exam, 2=Assignment, 3=Normal)\n"
             << "2. Process Highest Priority Request\n3. Display All Requests\n"
             << "4. Check Queue Status\n5. Back\n";
        choice = lmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1: {
            int sID = lmsReadInt("Student ID: ");
            string sName = lmsReadLine("Student Name: ");
            int bID = lmsReadInt("Book ID: ");
            string bTitle = lmsReadLine("Book Title: ");
            int prio = lmsReadInt("Priority (1-3): ");
            if (sID > 0 && bID > 0 && prio >= 1 && prio <= 3) {
                pq.Add(new PriorityBookRequestNode(sID, sName, bID, bTitle, prio));
                cout << "Priority request added.\n";
            } else {
                cout << "Invalid input or priority out of range (1-3).\n";
            }
            break;
        }
        case 2: {
            PriorityBookRequestNode* req = pq.Remove();
            if (req != nullptr) {
                cout << "Processed [P" << req->priority << "] " << req->studentName
                     << " for \"" << req->bookTitle << "\"\n";
                delete req;
            } else {
                cout << "Priority queue is empty.\n";
            }
            break;
        }
        case 3:
            pq.PrintQueue();
            break;
        case 4:
            cout << "Empty: " << (pq.IsEmpty() ? "Yes" : "No")
                 << " | Has Items: " << (pq.IsNotEmpty() ? "Yes" : "No")
                 << " | Count: " << pq.Size() << "\n";
            break;
        case 5:
            break;
        default:
            cout << "Select 1 to 5.\n";
        }
    } while (choice != 5);
}
