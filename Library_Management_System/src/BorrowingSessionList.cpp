#include "LmsModules.h"
#include <iostream>

using namespace std;

void runLab07BorrowingSession(BorrowingSessionList& session) {
    int choice;
    do {
        cout << "\n--- Module 7: Library Borrowing Session (Doubly Linked List) ---\n"
             << "1. Display Current Book\n2. Move to Next Book\n3. Move to Previous Book\n"
             << "4. Insert Book at the End\n5. Insert Book After Current Book\n"
             << "6. Remove Current Book\n7. Display Session (First to Last)\n"
             << "8. Display Session (Last to First)\n9. Back\n";
        choice = lmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1:
            session.PrintCurrent();
            break;
        case 2:
            session.Next();
            session.PrintCurrent();
            break;
        case 3:
            session.Previous();
            session.PrintCurrent();
            break;
        case 4: {
            int id = lmsReadInt("Book ID: ");
            string title = lmsReadLine("Book Title: ");
            if (id > 0) {
                session.InsertRight(new SessionBookNode(id, title));
                cout << "Book inserted at the end.\n";
            } else {
                cout << "Invalid Book ID.\n";
            }
            break;
        }
        case 5: {
            int id = lmsReadInt("Book ID: ");
            string title = lmsReadLine("Book Title: ");
            if (id > 0) {
                session.InsertAfterCurrent(new SessionBookNode(id, title));
                cout << "Book inserted after current book.\n";
            } else {
                cout << "Invalid Book ID.\n";
            }
            break;
        }
        case 6: {
            SessionBookNode* rem = session.RemoveCurrent();
            if (rem != nullptr) {
                cout << "Removed book: " << rem->bookID << " - " << rem->title << "\n";
                delete rem;
            } else {
                cout << "Nothing to remove; session is empty.\n";
            }
            break;
        }
        case 7:
            session.PrintForward();
            break;
        case 8:
            session.PrintBackward();
            break;
        case 9:
            break;
        default:
            cout << "Select 1 to 9.\n";
        }
    } while (choice != 9);
}
