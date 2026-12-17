#include "LmsModules.h"
#include <iostream>

using namespace std;

void runLab05CollectionList(BookCollectionList& list) {
    int choice;
    do {
        cout << "\n--- Module 5: Book Collection (Singly Linked List) ---\n"
             << "1. Display All Books\n2. Insert at Head\n3. Remove from Head\n"
             << "4. Insert at Index\n5. Remove at Index\n6. Swap Books\n"
             << "7. Sort by Book ID\n8. Reverse Collection\n9. Check Status\n10. Back\n";
        choice = lmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1:
            list.Print();
            break;
        case 2: {
            int id = lmsReadInt("Book ID: ");
            string title = lmsReadLine("Title: ");
            if (id > 0) list.Insert(new CollectionBookNode(id, title));
            else cout << "Invalid Book ID.\n";
            break;
        }
        case 3: {
            CollectionBookNode* rem = list.Remove();
            if (rem != nullptr) {
                cout << "Removed from head: " << rem->title << "\n";
                delete rem;
            } else {
                cout << "Collection is empty.\n";
            }
            break;
        }
        case 4: {
            int id = lmsReadInt("Book ID: ");
            string title = lmsReadLine("Title: ");
            int idx = lmsReadInt("Index: ");
            if (id > 0) list.InsertAt(new CollectionBookNode(id, title), idx);
            else cout << "Invalid Book ID.\n";
            break;
        }
        case 5: {
            int idx = lmsReadInt("Index to remove: ");
            CollectionBookNode* rem = list.RemoveAt(idx);
            if (rem != nullptr) {
                cout << "Removed: " << rem->title << "\n";
                delete rem;
            } else {
                cout << "Collection is empty.\n";
            }
            break;
        }
        case 6: {
            int i1 = lmsReadInt("First index: ");
            int i2 = lmsReadInt("Second index: ");
            list.Swap(i1, i2);
            break;
        }
        case 7:
            list.Sort();
            cout << "Sorted by Book ID ascending.\n";
            break;
        case 8:
            list.Reverse();
            cout << "Collection reversed.\n";
            break;
        case 9:
            cout << "Empty: " << (list.IsEmpty() ? "Yes" : "No")
                 << " | Count: " << list.Size() << "\n";
            break;
        case 10:
            break;
        default:
            cout << "Select 1 to 10.\n";
        }
    } while (choice != 10);
}
