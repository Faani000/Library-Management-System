#include "LmsModules.h"
#include <iostream>

using namespace std;

void runLab02Stack(ReturnedBookStack& pile) {
    int choice;
    do {
        cout << "\n--- Module 2: Returned Book Stack (LIFO) ---\n"
             << "1. Push Returned Book\n2. Pop Top Book\n3. View Top Book\n"
             << "4. Check IsEmpty\n5. Check IsNotEmpty\n6. Print Stack\n7. Back\n";
        choice = lmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1: {
            int id = lmsReadInt("Book ID: ");
            string title = lmsReadLine("Book Title: ");
            string author = lmsReadLine("Author: ");
            if (id > 0) {
                pile.Push(new ReturnedBookNode(id, title, author));
                cout << "Book pushed to returned pile.\n";
            } else {
                cout << "Book ID must be positive.\n";
            }
            break;
        }
        case 2: {
            ReturnedBookNode* book = pile.Pop();
            if (book != nullptr) {
                cout << "Popped: [" << book->bookID << "] " << book->title << "\n";
                delete book;
            } else {
                cout << "Pile is empty.\n";
            }
            break;
        }
        case 3: {
            ReturnedBookNode* topBook = pile.GetTopValue();
            if (topBook != nullptr) {
                cout << "Top Book: [" << topBook->bookID << "] " << topBook->title
                     << " (" << topBook->author << ")\n";
            } else {
                cout << "Pile is empty.\n";
            }
            break;
        }
        case 4:
            cout << (pile.IsEmpty() ? "Stack is EMPTY.\n" : "Stack is NOT empty.\n");
            break;
        case 5:
            cout << (pile.IsNotEmpty() ? "Stack CONTAINS books.\n" : "Stack is empty.\n");
            break;
        case 6:
            pile.PrintStack();
            break;
        case 7:
            break;
        default:
            cout << "Select 1 to 7.\n";
        }
    } while (choice != 7);
}
