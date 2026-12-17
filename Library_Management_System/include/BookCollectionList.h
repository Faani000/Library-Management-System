#ifndef BOOK_COLLECTION_LIST_H
#define BOOK_COLLECTION_LIST_H

#include <iostream>
#include <string>
#include <utility>

struct CollectionBookNode {
    int bookID;
    std::string title;
    CollectionBookNode* next;

    CollectionBookNode(int id = 0, const std::string& bookTitle = "",
                       CollectionBookNode* nxt = nullptr)
        : bookID(id), title(bookTitle), next(nxt) {}
};

class BookCollectionList {
private:
    CollectionBookNode* head;
    int count;

    CollectionBookNode* GetNodeAt(int index) const {
        if (index < 0 || index >= count) return nullptr;
        CollectionBookNode* curr = head;
        for (int i = 0; i < index && curr != nullptr; ++i) curr = curr->next;
        return curr;
    }

    void CopyBookData(CollectionBookNode* a, CollectionBookNode* b) {
        if (a == nullptr || b == nullptr) return;
        std::swap(a->bookID, b->bookID);
        std::swap(a->title, b->title);
    }

public:
    BookCollectionList() : head(nullptr), count(0) {}

    BookCollectionList(const BookCollectionList& other) : head(nullptr), count(0) {
        for (CollectionBookNode* curr = other.head; curr != nullptr; curr = curr->next) {
            InsertAt(new CollectionBookNode(curr->bookID, curr->title, nullptr), count);
        }
    }

    BookCollectionList& operator=(const BookCollectionList& other) {
        if (this == &other) return *this;
        while (IsNotEmpty()) delete Remove();
        for (CollectionBookNode* curr = other.head; curr != nullptr; curr = curr->next) {
            InsertAt(new CollectionBookNode(curr->bookID, curr->title, nullptr), count);
        }
        return *this;
    }

    ~BookCollectionList() {
        while (IsNotEmpty()) delete Remove();
    }

    bool IsEmpty() const { return head == nullptr; }
    bool IsNotEmpty() const { return head != nullptr; }
    int Size() const { return count; }

    void Insert(CollectionBookNode* book) {
        if (book == nullptr) return;
        book->next = head;
        head = book;
        ++count;
    }

    CollectionBookNode* Remove() {
        if (IsEmpty()) return nullptr;
        CollectionBookNode* removed = head;
        head = head->next;
        removed->next = nullptr;
        --count;
        return removed;
    }

    void InsertAt(CollectionBookNode* book, int index) {
        if (book == nullptr) return;
        if (index < 0) index = 0;
        if (index > count) index = count;
        if (index == 0) { Insert(book); return; }
        CollectionBookNode* prev = GetNodeAt(index - 1);
        book->next = prev->next;
        prev->next = book;
        ++count;
    }

    CollectionBookNode* RemoveAt(int index) {
        if (IsEmpty()) return nullptr;
        if (index < 0) index = 0;
        if (index >= count) index = count - 1;
        if (index == 0) return Remove();
        CollectionBookNode* prev = GetNodeAt(index - 1);
        CollectionBookNode* target = prev->next;
        prev->next = target->next;
        target->next = nullptr;
        --count;
        return target;
    }

    void Swap(int index1, int index2) {
        if (index1 < 0 || index1 >= count || index2 < 0 || index2 >= count || index1 == index2) return;
        CopyBookData(GetNodeAt(index1), GetNodeAt(index2));
    }

    void Sort() {
        if (count < 2) return;
        for (CollectionBookNode* i = head; i != nullptr; i = i->next) {
            for (CollectionBookNode* j = i->next; j != nullptr; j = j->next) {
                if (i->bookID > j->bookID) CopyBookData(i, j);
            }
        }
    }

    void Reverse() {
        CollectionBookNode* prev = nullptr;
        CollectionBookNode* curr = head;
        while (curr != nullptr) {
            CollectionBookNode* nxt = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nxt;
        }
        head = prev;
    }

    void Print() const {
        if (IsEmpty()) {
            std::cout << "Book collection is empty.\n";
            return;
        }
        std::cout << "\nIndex\tBook ID\tTitle\n";
        std::cout << "----------------------------------------\n";
        int idx = 0;
        for (CollectionBookNode* curr = head; curr != nullptr; curr = curr->next) {
            std::cout << idx++ << "\t" << curr->bookID << "\t" << curr->title << "\n";
        }
        std::cout << "Total books: " << count << "\n";
    }
};

#endif
