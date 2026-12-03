#include <iostream>
#include <string>
#include "doubly_linked_list.h"
#include "hash_table.h"
#include "input.h"
#include "menu.h"
using namespace std;

void RunBorrowingSession(DoublyLinkedList& session) {
    bool inSession = true;
    while (inSession) {
        DisplaySessionMenu();
        int choice = ReadInt("Enter your choice (1-9): ");
        if (cin.eof() && choice == -1) {
            return;
        }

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
            int id;
            string title;
            ReadBookDetails(id, title);
            if (title.empty()) {
                cout << "Title cannot be empty. Book was not added.\n";
                break;
            }
            session.InsertRight(new dNode(id, title));
            cout << "Book inserted at the end.\n";
            break;
        }
        case 5: {
            int id;
            string title;
            ReadBookDetails(id, title);
            if (title.empty()) {
                cout << "Title cannot be empty. Book was not added.\n";
                break;
            }
            session.InsertAfterCurrent(new dNode(id, title));
            cout << "Book inserted after the current book.\n";
            break;
        }
        case 6: {
            dNode* removed = session.RemoveCurrent();
            if (removed != nullptr) {
                cout << "Removed book: " << removed->bookID
                     << " - " << removed->title << endl;
                delete removed;
                cout << "Current pointer moved to the next book, "
                        "or previous book if no next book exists.\n";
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
            inSession = false;
            cout << "Returning to Main Menu.\n";
            break;
        default:
            cout << "Invalid choice. Select a number from 1 to 9.\n";
        }
    }
}

int main() {
    HashTable library;
    DoublyLinkedList session;

    // Predefined starter book records from Lab 09 (101, 121, 131 collide at index 1).
    library.Insert(101, "Data Structures", false);
    library.Insert(102, "Database Systems", false);
    library.Insert(115, "Operating Systems", false);
    library.Insert(121, "Artificial Intelligence", false);
    library.Insert(131, "Web Engineering", false);

    // Starter entries for the Lab 07 borrowing session.
    session.InsertRight(new dNode(101, "Data Structures"));
    session.InsertRight(new dNode(102, "Database Systems"));
    session.InsertRight(new dNode(103, "Operating Systems"));

    cout << "Library Book Record Lookup System initialized.\n";
    library.Display();

    bool running = true;
    while (running) {
        DisplayMenu();
        int choice = ReadInt("Enter your choice (1-6): ");
        if (cin.eof() && choice == -1) {
            break;
        }

        switch (choice) {
        case 1: {
            int id;
            string title;
            ReadBookDetails(id, title);
            library.Insert(id, title);
            break;
        }
        case 2: {
            int id = ReadInt("Enter Book ID to search: ");
            library.Search(id);
            break;
        }
        case 3: {
            int id = ReadInt("Enter Book ID to delete: ");
            library.Remove(id);
            break;
        }
        case 4:
            library.Display();
            break;
        case 5:
            RunBorrowingSession(session);
            break;
        case 6:
            running = false;
            cout << "Exiting Library System. Releasing allocated memory...\n";
            break;
        default:
            cout << "Invalid choice. Select a number from 1 to 6.\n";
        }
    }

    return 0;
}
