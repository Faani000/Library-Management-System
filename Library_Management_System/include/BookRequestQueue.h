#ifndef BOOK_REQUEST_QUEUE_H
#define BOOK_REQUEST_QUEUE_H

#include <iostream>
#include <string>

struct BookRequestNode {
    int studentID;
    std::string studentName;
    int bookID;
    std::string bookTitle;
    BookRequestNode* next;

    BookRequestNode(int sID, const std::string& sName,
                    int bID, const std::string& bTitle,
                    BookRequestNode* nxt = nullptr)
        : studentID(sID), studentName(sName), bookID(bID), bookTitle(bTitle), next(nxt) {}
};

class BookRequestQueue {
private:
    BookRequestNode* front;
    BookRequestNode* rear;
    int count;

    void clear() {
        while (front != nullptr) {
            BookRequestNode* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
        count = 0;
    }

public:
    BookRequestQueue() : front(nullptr), rear(nullptr), count(0) {}

    BookRequestQueue(const BookRequestQueue& other)
        : front(nullptr), rear(nullptr), count(0) {
        for (BookRequestNode* curr = other.front; curr != nullptr; curr = curr->next) {
            EnQueue(new BookRequestNode(curr->studentID, curr->studentName,
                                        curr->bookID, curr->bookTitle, nullptr));
        }
    }

    BookRequestQueue& operator=(const BookRequestQueue& other) {
        if (this == &other) return *this;
        clear();
        for (BookRequestNode* curr = other.front; curr != nullptr; curr = curr->next) {
            EnQueue(new BookRequestNode(curr->studentID, curr->studentName,
                                        curr->bookID, curr->bookTitle, nullptr));
        }
        return *this;
    }

    ~BookRequestQueue() { clear(); }

    void EnQueue(BookRequestNode* request) {
        if (request == nullptr) return;
        request->next = nullptr;
        if (rear == nullptr) front = rear = request;
        else { rear->next = request; rear = request; }
        ++count;
    }

    BookRequestNode* DeQueue() {
        if (front == nullptr) return nullptr;
        BookRequestNode* served = front;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        served->next = nullptr;
        --count;
        return served;
    }

    bool IsEmpty() const { return front == nullptr; }
    bool IsNotEmpty() const { return front != nullptr; }
    int Size() const { return count; }

    void PrintQueue() const {
        if (IsEmpty()) {
            std::cout << "Request queue is empty.\n";
            return;
        }
        std::cout << "\n--- Book Request Queue (FRONT -> REAR) ---\n";
        for (BookRequestNode* curr = front; curr != nullptr; curr = curr->next) {
            std::cout << "Student [" << curr->studentID << "] " << curr->studentName
                      << " -> Book [" << curr->bookID << "] " << curr->bookTitle << "\n";
        }
        std::cout << "Total pending requests: " << count << "\n";
    }
};

#endif
