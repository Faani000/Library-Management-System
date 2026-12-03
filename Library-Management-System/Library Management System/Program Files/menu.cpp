#include <iostream>
#include "menu.h"
using namespace std;

void DisplayMenu() {
    cout << "\n===== Library Book Record Lookup (Hash Table) =====\n";
    cout << "1. Insert New Book\n";
    cout << "2. Search Book by ID\n";
    cout << "3. Delete Book by ID\n";
    cout << "4. Display All Hash Table Indexes\n";
    cout << "5. Borrowing Session (Doubly Linked List)\n";
    cout << "6. Exit\n";
}

void DisplaySessionMenu() {
    cout << "\n===== Library Borrowing Session =====\n";
    cout << "1. Display Current Book\n";
    cout << "2. Move to Next Book\n";
    cout << "3. Move to Previous Book\n";
    cout << "4. Insert Book at the End\n";
    cout << "5. Insert Book After Current Book\n";
    cout << "6. Remove Current Book\n";
    cout << "7. Display Session from First to Last\n";
    cout << "8. Display Session from Last to First\n";
    cout << "9. Back to Main Menu\n";
}
