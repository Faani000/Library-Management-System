#include <iostream>
#include "hash_table.h"
using namespace std;

BookNode::BookNode(int id, const string& name) {
    bookID = id;
    title = name;
    next = nullptr;
}

HashTable::HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = nullptr;
    }
}

HashTable::~HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        BookNode* current = table[i];
        while (current != nullptr) {
            BookNode* temp = current;
            current = current->next;
            delete temp;
        }
        table[i] = nullptr;
    }
}

int HashTable::HashFunction(int key) const {
    return key % TABLE_SIZE;
}

int HashTable::GetBucketIndex(int id) const {
    return HashFunction(id);
}

bool HashTable::Insert(int id, const string& title, bool verbose) {
    if (id <= 0) {
        if (verbose) {
            cout << "Invalid Book ID. Please enter a positive integer.\n";
        }
        return false;
    }
    if (title.empty()) {
        if (verbose) {
            cout << "Book title cannot be empty. Book was not inserted.\n";
        }
        return false;
    }

    int index = HashFunction(id);
    BookNode* current = table[index];

    while (current != nullptr) {
        if (current->bookID == id) {
            if (verbose) {
                cout << "Book ID " << id << " already exists at index " << index
                     << ". Duplicate not allowed.\n";
            }
            return false;
        }
        current = current->next;
    }

    bool hadCollision = (table[index] != nullptr);
    BookNode* newNode = new BookNode(id, title);
    newNode->next = table[index];
    table[index] = newNode;

    if (verbose) {
        cout << "Book inserted at index " << index << " (" << id << " % " << TABLE_SIZE << ").";
        if (hadCollision) {
            cout << " Collision handled via separate chaining.";
        }
        cout << "\n";
    }
    return true;
}

BookNode* HashTable::Search(int id, bool verbose) const {
    if (id <= 0) {
        if (verbose) {
            cout << "Invalid Book ID. Please enter a positive integer.\n";
        }
        return nullptr;
    }

    int index = HashFunction(id);
    BookNode* current = table[index];

    if (current == nullptr) {
        if (verbose) {
            cout << "Book not found. Index " << index << " is empty.\n";
        }
        return nullptr;
    }

    while (current != nullptr) {
        if (current->bookID == id) {
            if (verbose) {
                cout << "Book Found at index " << index << "!\n";
                cout << "Book ID: " << current->bookID << "\n";
                cout << "Title  : " << current->title << "\n";
            }
            return current;
        }
        current = current->next;
    }

    if (verbose) {
        cout << "Book ID " << id << " not found in chain at index " << index << ".\n";
    }
    return nullptr;
}

bool HashTable::Remove(int id, bool verbose) {
    if (id <= 0) {
        if (verbose) {
            cout << "Invalid Book ID. Please enter a positive integer.\n";
        }
        return false;
    }

    int index = HashFunction(id);
    BookNode* current = table[index];
    BookNode* previous = nullptr;

    if (current == nullptr) {
        if (verbose) {
            cout << "Book not found. Index " << index << " is empty.\n";
        }
        return false;
    }

    while (current != nullptr) {
        if (current->bookID == id) {
            if (previous == nullptr) {
                table[index] = current->next;
            } else {
                previous->next = current->next;
            }
            if (verbose) {
                cout << "Deleted Book [" << current->bookID << ", "
                     << current->title << "] from index " << index << ".\n";
            }
            delete current;
            return true;
        }
        previous = current;
        current = current->next;
    }

    if (verbose) {
        cout << "Book ID " << id << " not found at index " << index << ".\n";
    }
    return false;
}

void HashTable::Display() const {
    cout << "\n--- Library Book Hash Table (Size = " << TABLE_SIZE << ") ---\n";
    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << "Index " << i << ": ";
        BookNode* current = table[i];
        while (current != nullptr) {
            cout << "[" << current->bookID << ", " << current->title << "] -> ";
            current = current->next;
        }
        cout << "NULL\n";
    }
}
