#include "LmsModules.h"
#include <iostream>

using namespace std;

void runLab09HashTable(BookHashTable& library) {
    int choice;
    do {
        cout << "\n--- Module 9: Book Record Lookup (Hash Table) ---\n"
             << "1. Insert New Book\n2. Search Book by ID\n3. Delete Book by ID\n"
             << "4. Display All Hash Table Indexes\n5. Back\n";
        choice = lmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1: {
            int id = lmsReadInt("Enter Book ID: ");
            string title = lmsReadLine("Enter Book Title: ");
            library.Insert(id, title, true);
            break;
        }
        case 2: {
            int id = lmsReadInt("Enter Book ID to search: ");
            library.Search(id, true);
            break;
        }
        case 3: {
            int id = lmsReadInt("Enter Book ID to delete: ");
            library.Remove(id, true);
            break;
        }
        case 4:
            library.Display();
            break;
        case 5:
            break;
        default:
            cout << "Select 1 to 5.\n";
        }
    } while (choice != 5);
}
