#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <string>
using namespace std;

const int TABLE_SIZE = 10;

// Each node stores one book record in a separate-chaining bucket.
struct BookNode {
    int bookID;
    string title;
    BookNode* next;

    BookNode(int id, const string& name);
};

class HashTable {
private:
    BookNode* table[TABLE_SIZE];

    int HashFunction(int key) const;

public:
    HashTable();
    ~HashTable();

    int GetBucketIndex(int id) const;
    bool Insert(int id, const string& title, bool verbose = true);
    BookNode* Search(int id, bool verbose = true) const;
    bool Remove(int id, bool verbose = true);
    void Display() const;
};

#endif
