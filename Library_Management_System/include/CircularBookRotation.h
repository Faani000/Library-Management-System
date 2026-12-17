#ifndef CIRCULAR_BOOK_ROTATION_H
#define CIRCULAR_BOOK_ROTATION_H

#include <iostream>
#include <string>
#include <utility>

struct FeaturedBookNode {
    int bookID;
    std::string title;
    FeaturedBookNode* next;

    FeaturedBookNode(int id = 0, const std::string& bookTitle = "",
                     FeaturedBookNode* nxt = nullptr)
        : bookID(id), title(bookTitle), next(nxt) {}
};

class CircularBookRotation {
private:
    FeaturedBookNode* head;
    FeaturedBookNode* cursor;
    int count;

    int NormalizeIndex(int index) const {
        if (count == 0) return 0;
        return ((index % count) + count) % count;
    }

    FeaturedBookNode* GetNodeAt(int index) const {
        if (head == nullptr || count == 0) return nullptr;
        int norm = NormalizeIndex(index);
        FeaturedBookNode* curr = head->next;
        for (int i = 0; i < norm; ++i) curr = curr->next;
        return curr;
    }

    void SwapData(FeaturedBookNode* a, FeaturedBookNode* b) {
        if (a == nullptr || b == nullptr) return;
        std::swap(a->bookID, b->bookID);
        std::swap(a->title, b->title);
    }

public:
    CircularBookRotation() : head(nullptr), cursor(nullptr), count(0) {}

    CircularBookRotation(const CircularBookRotation& other)
        : head(nullptr), cursor(nullptr), count(0) {
        if (other.head == nullptr || other.count == 0) return;
        FeaturedBookNode* curr = other.head->next;
        for (int i = 0; i < other.count; ++i) {
            InsertAt(new FeaturedBookNode(curr->bookID, curr->title, nullptr), count);
            curr = curr->next;
        }
    }

    CircularBookRotation& operator=(const CircularBookRotation& other) {
        if (this == &other) return *this;
        while (IsNotEmpty()) delete Remove();
        if (other.head == nullptr || other.count == 0) return *this;
        FeaturedBookNode* curr = other.head->next;
        for (int i = 0; i < other.count; ++i) {
            InsertAt(new FeaturedBookNode(curr->bookID, curr->title, nullptr), count);
            curr = curr->next;
        }
        return *this;
    }

    ~CircularBookRotation() {
        while (IsNotEmpty()) delete Remove();
    }

    bool IsEmpty() const { return count == 0 || head == nullptr; }
    bool IsNotEmpty() const { return count > 0 && head != nullptr; }
    int Size() const { return count; }

    void Insert(FeaturedBookNode* book) {
        if (book == nullptr) return;
        if (head == nullptr) {
            head = book;
            book->next = book;
            cursor = book;
        } else {
            book->next = head->next;
            head->next = book;
        }
        ++count;
    }

    FeaturedBookNode* Remove() {
        if (IsEmpty()) return nullptr;
        FeaturedBookNode* first = head->next;
        if (first == head) {
            head = nullptr;
            cursor = nullptr;
        } else {
            head->next = first->next;
            if (cursor == first) cursor = head->next;
        }
        first->next = nullptr;
        --count;
        return first;
    }

    void InsertAt(FeaturedBookNode* book, int index) {
        if (book == nullptr) return;
        if (count == 0 || head == nullptr) {
            head = book;
            book->next = book;
            cursor = book;
            ++count;
            return;
        }
        if (index < 0) index = NormalizeIndex(index);
        else if (index > count) index %= count;

        if (index == 0) { Insert(book); return; }
        if (index == count) {
            book->next = head->next;
            head->next = book;
            head = book;
            ++count;
            return;
        }
        FeaturedBookNode* prev = GetNodeAt(index - 1);
        book->next = prev->next;
        prev->next = book;
        ++count;
    }

    FeaturedBookNode* RemoveAt(int index) {
        if (IsEmpty()) return nullptr;
        int norm = NormalizeIndex(index);
        if (norm == 0) return Remove();
        FeaturedBookNode* prev = GetNodeAt(norm - 1);
        FeaturedBookNode* target = prev->next;
        prev->next = target->next;
        if (target == head) head = prev;
        if (cursor == target) cursor = (head != nullptr) ? head->next : nullptr;
        target->next = nullptr;
        --count;
        return target;
    }

    void Swap(int index1, int index2) {
        if (IsEmpty()) return;
        int idx1 = NormalizeIndex(index1);
        int idx2 = NormalizeIndex(index2);
        if (idx1 == idx2) return;
        SwapData(GetNodeAt(idx1), GetNodeAt(idx2));
    }

    void Sort() {
        if (count < 2) return;
        FeaturedBookNode* iNode = head->next;
        for (int i = 0; i < count - 1; ++i) {
            FeaturedBookNode* jNode = iNode->next;
            for (int j = i + 1; j < count; ++j) {
                if (iNode->bookID > jNode->bookID) SwapData(iNode, jNode);
                jNode = jNode->next;
            }
            iNode = iNode->next;
        }
    }

    void Reverse() {
        if (count < 2) return;
        FeaturedBookNode* oldTail = head;
        FeaturedBookNode* oldFirst = head->next;
        FeaturedBookNode* prev = oldTail;
        FeaturedBookNode* curr = oldFirst;
        while (curr != oldTail) {
            FeaturedBookNode* nxt = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nxt;
        }
        oldTail->next = prev;
        head = oldFirst;
    }

    FeaturedBookNode* MoveNext() {
        if (IsEmpty()) return nullptr;
        cursor = (cursor == nullptr) ? head->next : cursor->next;
        return cursor;
    }

    void Print() const {
        if (IsEmpty()) {
            std::cout << "No featured books in rotation.\n";
            return;
        }
        std::cout << "\nIndex\tBook ID\tTitle\n";
        std::cout << "----------------------------------------\n";
        FeaturedBookNode* curr = head->next;
        for (int i = 0; i < count; ++i) {
            std::cout << i << "\t" << curr->bookID << "\t" << curr->title
                      << (curr == cursor ? "  <-- DISPLAY CURSOR" : "") << "\n";
            curr = curr->next;
        }
        std::cout << "Total featured books: " << count
                  << " (Tail [" << head->bookID << "] -> Head [" << head->next->bookID << "])\n";
    }

    void PrintCycle(int steps) const {
        if (IsEmpty() || steps <= 0) {
            std::cout << "Collection is empty or step count is invalid.\n";
            return;
        }
        FeaturedBookNode* curr = (cursor != nullptr) ? cursor : head->next;
        std::cout << "\n--- Circular Display Cycle (" << steps << " steps) ---\n";
        for (int i = 0; i < steps; ++i) {
            std::cout << "Step " << (i + 1) << ": [" << curr->bookID << "] " << curr->title << "\n";
            curr = curr->next;
        }
    }
};

#endif
