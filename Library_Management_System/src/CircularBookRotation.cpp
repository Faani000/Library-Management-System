#include "LmsModules.h"
#include <iostream>

using namespace std;

void runLab06CircularRotation(CircularBookRotation& circle) {
    int choice;
    do {
        cout << "\n--- Module 6: Circular Featured Book Rotation ---\n"
             << "1. Display All Books\n2. Insert at Head (After Pivot)\n"
             << "3. Remove from Head (After Pivot)\n4. Insert at Index\n"
             << "5. Remove at Index\n6. Swap Books\n7. Sort by ID\n"
             << "8. Reverse Collection\n9. Move to Next Book\n10. Check Status\n"
             << "11. Preview Circular Cycle\n12. Back\n";
        choice = lmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1:
            circle.Print();
            break;
        case 2: {
            int id = lmsReadInt("Book ID: ");
            string title = lmsReadLine("Title: ");
            if (id > 0) circle.Insert(new FeaturedBookNode(id, title));
            else cout << "Invalid Book ID.\n";
            break;
        }
        case 3: {
            FeaturedBookNode* rem = circle.Remove();
            if (rem != nullptr) {
                cout << "Removed: " << rem->title << "\n";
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
            if (id > 0) circle.InsertAt(new FeaturedBookNode(id, title), idx);
            else cout << "Invalid Book ID.\n";
            break;
        }
        case 5: {
            int idx = lmsReadInt("Index to remove: ");
            FeaturedBookNode* rem = circle.RemoveAt(idx);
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
            circle.Swap(i1, i2);
            break;
        }
        case 7:
            circle.Sort();
            cout << "Sorted by Book ID.\n";
            break;
        case 8:
            circle.Reverse();
            cout << "Reversed circular list.\n";
            break;
        case 9: {
            FeaturedBookNode* nxt = circle.MoveNext();
            if (nxt != nullptr) {
                cout << "Now displaying: [" << nxt->bookID << "] " << nxt->title << "\n";
            } else {
                cout << "Collection is empty.\n";
            }
            break;
        }
        case 10:
            cout << "Empty: " << (circle.IsEmpty() ? "Yes" : "No")
                 << " | Has Items: " << (circle.IsNotEmpty() ? "Yes" : "No")
                 << " | Count: " << circle.Size() << "\n";
            break;
        case 11: {
            int steps = lmsReadInt("How many steps to rotate? ");
            circle.PrintCycle(steps);
            break;
        }
        case 12:
            break;
        default:
            cout << "Select 1 to 12.\n";
        }
    } while (choice != 12);
}
