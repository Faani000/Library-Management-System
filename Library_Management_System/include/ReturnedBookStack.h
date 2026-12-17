#ifndef RETURNED_BOOK_STACK_H
#define RETURNED_BOOK_STACK_H

#include <iostream>
#include <string>

struct ReturnedBookNode {
    int bookID;
    std::string title;
    std::string author;
    ReturnedBookNode* next;

    ReturnedBookNode(int id, const std::string& bookTitle,
                     const std::string& bookAuthor, ReturnedBookNode* nxt = nullptr)
        : bookID(id), title(bookTitle), author(bookAuthor), next(nxt) {}
};

class ReturnedBookStack {
private:
    ReturnedBookNode* top;
    int count;

    void clear() {
        while (top != nullptr) {
            ReturnedBookNode* temp = top;
            top = top->next;
            delete temp;
        }
        count = 0;
    }

public:
    ReturnedBookStack() : top(nullptr), count(0) {}

    ReturnedBookStack(const ReturnedBookStack& other) : top(nullptr), count(0) {
        ReturnedBookNode* src = other.top;
        ReturnedBookNode* copyHead = nullptr;
        ReturnedBookNode* copyTail = nullptr;
        while (src != nullptr) {
            ReturnedBookNode* node = new ReturnedBookNode(src->bookID, src->title, src->author, nullptr);
            if (copyHead == nullptr) copyHead = copyTail = node;
            else { copyTail->next = node; copyTail = node; }
            ++count;
            src = src->next;
        }
        top = copyHead;
    }

    ReturnedBookStack& operator=(const ReturnedBookStack& other) {
        if (this == &other) return *this;
        clear();
        ReturnedBookNode* src = other.top;
        ReturnedBookNode* copyHead = nullptr;
        ReturnedBookNode* copyTail = nullptr;
        while (src != nullptr) {
            ReturnedBookNode* node = new ReturnedBookNode(src->bookID, src->title, src->author, nullptr);
            if (copyHead == nullptr) copyHead = copyTail = node;
            else { copyTail->next = node; copyTail = node; }
            ++count;
            src = src->next;
        }
        top = copyHead;
        return *this;
    }

    ~ReturnedBookStack() { clear(); }

    void Push(ReturnedBookNode* book) {
        if (book == nullptr) return;
        book->next = top;
        top = book;
        ++count;
    }

    ReturnedBookNode* Pop() {
        if (IsEmpty()) return nullptr;
        ReturnedBookNode* popped = top;
        top = top->next;
        popped->next = nullptr;
        --count;
        return popped;
    }

    ReturnedBookNode* GetTopValue() const { return top; }
    bool IsEmpty() const { return top == nullptr; }
    bool IsNotEmpty() const { return top != nullptr; }
    int Size() const { return count; }

    void PrintStack() const {
        if (IsEmpty()) {
            std::cout << "Returned book pile is empty.\n";
            return;
        }
        std::cout << "\n--- Returned Books Pile (TOP -> BOTTOM) ---\n";
        for (ReturnedBookNode* curr = top; curr != nullptr; curr = curr->next) {
            std::cout << "[" << curr->bookID << "] " << curr->title
                      << " by " << curr->author
                      << (curr == top ? "  <-- TOP" : "") << "\n";
        }
        std::cout << "Total books in pile: " << count << "\n";
    }
};

#endif
