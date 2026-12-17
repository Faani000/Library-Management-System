#ifndef BORROWING_SESSION_LIST_H
#define BORROWING_SESSION_LIST_H

#include <iostream>
#include <string>

struct SessionBookNode {
    int bookID;
    std::string title;
    SessionBookNode* left;
    SessionBookNode* right;

    SessionBookNode(int id, const std::string& name,
                    SessionBookNode* l = nullptr, SessionBookNode* r = nullptr)
        : bookID(id), title(name), left(l), right(r) {}
};

class BorrowingSessionList {
private:
    SessionBookNode* head;
    SessionBookNode* tail;
    SessionBookNode* current;

    void clear() {
        SessionBookNode* node = head;
        while (node != nullptr) {
            SessionBookNode* nextNode = node->right;
            delete node;
            node = nextNode;
        }
        head = tail = current = nullptr;
    }

public:
    BorrowingSessionList() : head(nullptr), tail(nullptr), current(nullptr) {}

    BorrowingSessionList(const BorrowingSessionList& other)
        : head(nullptr), tail(nullptr), current(nullptr) {
        for (SessionBookNode* node = other.head; node != nullptr; node = node->right) {
            InsertRight(new SessionBookNode(node->bookID, node->title));
            if (node == other.current) current = tail;
        }
    }

    BorrowingSessionList& operator=(const BorrowingSessionList& other) {
        if (this == &other) return *this;
        clear();
        for (SessionBookNode* node = other.head; node != nullptr; node = node->right) {
            InsertRight(new SessionBookNode(node->bookID, node->title));
            if (node == other.current) current = tail;
        }
        return *this;
    }

    ~BorrowingSessionList() { clear(); }

    bool IsEmpty() const { return head == nullptr; }

    void InsertRight(SessionBookNode* node) {
        if (node == nullptr) return;
        node->left = tail;
        node->right = nullptr;
        if (tail != nullptr) tail->right = node;
        else head = node;
        tail = node;
        if (current == nullptr) current = node;
    }

    void Next() {
        if (current != nullptr && current->right != nullptr) current = current->right;
        else std::cout << "No next book.\n";
    }

    void Previous() {
        if (current != nullptr && current->left != nullptr) current = current->left;
        else std::cout << "No previous book.\n";
    }

    void PrintCurrent() const {
        if (current == nullptr) {
            std::cout << "The borrowing session is empty.\n";
            return;
        }
        std::cout << "Current Book: " << current->bookID << " - " << current->title << "\n";
    }

    void InsertAfterCurrent(SessionBookNode* node) {
        if (node == nullptr) return;
        if (current == nullptr) { InsertRight(node); return; }
        node->left = current;
        node->right = current->right;
        if (current->right != nullptr) current->right->left = node;
        else tail = node;
        current->right = node;
    }

    SessionBookNode* RemoveCurrent() {
        if (current == nullptr) return nullptr;
        SessionBookNode* removed = current;
        SessionBookNode* previous = current->left;
        SessionBookNode* nextNode = current->right;
        if (previous != nullptr) previous->right = nextNode;
        else head = nextNode;
        if (nextNode != nullptr) nextNode->left = previous;
        else tail = previous;
        current = (nextNode != nullptr) ? nextNode : previous;
        removed->left = nullptr;
        removed->right = nullptr;
        return removed;
    }

    void PrintForward() const {
        std::cout << "\nBorrowing Session (Forward):\n";
        if (head == nullptr) { std::cout << "Session is empty.\n"; return; }
        for (SessionBookNode* node = head; node != nullptr; node = node->right) {
            std::cout << node->bookID << " - " << node->title
                      << (node == current ? " [CURRENT]" : "") << "\n";
        }
    }

    void PrintBackward() const {
        std::cout << "\nBorrowing Session (Backward):\n";
        if (tail == nullptr) { std::cout << "Session is empty.\n"; return; }
        for (SessionBookNode* node = tail; node != nullptr; node = node->left) {
            std::cout << node->bookID << " - " << node->title
                      << (node == current ? " [CURRENT]" : "") << "\n";
        }
    }
};

#endif
