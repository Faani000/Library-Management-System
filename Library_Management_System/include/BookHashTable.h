#ifndef BOOK_HASH_TABLE_H
#define BOOK_HASH_TABLE_H

#include <iostream>
#include <string>

const int BOOK_TABLE_SIZE = 10;

struct HashedBookNode {
    int bookID;
    std::string title;
    HashedBookNode* next;

    HashedBookNode(int id, const std::string& name, HashedBookNode* nxt = nullptr)
        : bookID(id), title(name), next(nxt) {}
};

class BookHashTable {
private:
    HashedBookNode* table[BOOK_TABLE_SIZE];

    int HashFunction(int key) const {
        return ((key % BOOK_TABLE_SIZE) + BOOK_TABLE_SIZE) % BOOK_TABLE_SIZE;
    }

    void clear() {
        for (int i = 0; i < BOOK_TABLE_SIZE; ++i) {
            HashedBookNode* curr = table[i];
            while (curr != nullptr) {
                HashedBookNode* temp = curr;
                curr = curr->next;
                delete temp;
            }
            table[i] = nullptr;
        }
    }

public:
    BookHashTable() {
        for (int i = 0; i < BOOK_TABLE_SIZE; ++i) table[i] = nullptr;
    }

    BookHashTable(const BookHashTable& other) {
        for (int i = 0; i < BOOK_TABLE_SIZE; ++i) table[i] = nullptr;
        for (int i = 0; i < BOOK_TABLE_SIZE; ++i) {
            HashedBookNode* curr = other.table[i];
            HashedBookNode* tailPtr = nullptr;
            while (curr != nullptr) {
                HashedBookNode* copyNode = new HashedBookNode(curr->bookID, curr->title, nullptr);
                if (table[i] == nullptr) table[i] = tailPtr = copyNode;
                else { tailPtr->next = copyNode; tailPtr = copyNode; }
                curr = curr->next;
            }
        }
    }

    BookHashTable& operator=(const BookHashTable& other) {
        if (this == &other) return *this;
        clear();
        for (int i = 0; i < BOOK_TABLE_SIZE; ++i) {
            HashedBookNode* curr = other.table[i];
            HashedBookNode* tailPtr = nullptr;
            while (curr != nullptr) {
                HashedBookNode* copyNode = new HashedBookNode(curr->bookID, curr->title, nullptr);
                if (table[i] == nullptr) table[i] = tailPtr = copyNode;
                else { tailPtr->next = copyNode; tailPtr = copyNode; }
                curr = curr->next;
            }
        }
        return *this;
    }

    ~BookHashTable() { clear(); }

    int GetBucketIndex(int id) const { return HashFunction(id); }

    bool Insert(int id, const std::string& title, bool verbose = true) {
        if (id <= 0) {
            if (verbose) std::cout << "Invalid Book ID. Please enter a positive integer.\n";
            return false;
        }
        if (title.empty()) {
            if (verbose) std::cout << "Book title cannot be empty.\n";
            return false;
        }
        int index = HashFunction(id);
        HashedBookNode* curr = table[index];
        while (curr != nullptr) {
            if (curr->bookID == id) {
                if (verbose) {
                    std::cout << "Book ID " << id << " already exists at index " << index
                              << ". Duplicate not allowed.\n";
                }
                return false;
            }
            curr = curr->next;
        }
        bool hadCollision = (table[index] != nullptr);
        HashedBookNode* newNode = new HashedBookNode(id, title, table[index]);
        table[index] = newNode;

        if (verbose) {
            std::cout << "Book inserted at index " << index << " (" << id << " % "
                      << BOOK_TABLE_SIZE << ").";
            if (hadCollision) std::cout << " Collision handled via separate chaining.";
            std::cout << "\n";
        }
        return true;
    }

    HashedBookNode* Search(int id, bool verbose = true) const {
        if (id <= 0) {
            if (verbose) std::cout << "Invalid Book ID. Please enter a positive integer.\n";
            return nullptr;
        }
        int index = HashFunction(id);
        HashedBookNode* curr = table[index];
        if (curr == nullptr) {
            if (verbose) std::cout << "Book not found. Index " << index << " is empty.\n";
            return nullptr;
        }
        while (curr != nullptr) {
            if (curr->bookID == id) {
                if (verbose) {
                    std::cout << "Book Found at index " << index << "!\n"
                              << "Book ID: " << curr->bookID << "\n"
                              << "Title  : " << curr->title << "\n";
                }
                return curr;
            }
            curr = curr->next;
        }
        if (verbose) {
            std::cout << "Book ID " << id << " not found in chain at index " << index << ".\n";
        }
        return nullptr;
    }

    bool Remove(int id, bool verbose = true) {
        if (id <= 0) {
            if (verbose) std::cout << "Invalid Book ID. Please enter a positive integer.\n";
            return false;
        }
        int index = HashFunction(id);
        HashedBookNode* curr = table[index];
        HashedBookNode* prev = nullptr;
        while (curr != nullptr) {
            if (curr->bookID == id) {
                if (prev == nullptr) table[index] = curr->next;
                else prev->next = curr->next;
                if (verbose) {
                    std::cout << "Deleted Book [" << curr->bookID << ", "
                              << curr->title << "] from index " << index << ".\n";
                }
                delete curr;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        if (verbose) {
            std::cout << "Book ID " << id << " not found at index " << index << ".\n";
        }
        return false;
    }

    void Display() const {
        std::cout << "\n--- Library Book Hash Table (Size = " << BOOK_TABLE_SIZE << ") ---\n";
        for (int i = 0; i < BOOK_TABLE_SIZE; ++i) {
            std::cout << "Index " << i << ": ";
            HashedBookNode* curr = table[i];
            while (curr != nullptr) {
                std::cout << "[" << curr->bookID << ", " << curr->title << "] -> ";
                curr = curr->next;
            }
            std::cout << "NULL\n";
        }
    }
};

#endif
