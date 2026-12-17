#ifndef PRIORITY_BOOK_QUEUE_H
#define PRIORITY_BOOK_QUEUE_H

#include <iostream>
#include <string>

struct PriorityBookRequestNode {
    int studentID;
    std::string studentName;
    int bookID;
    std::string bookTitle;
    int priority;
    PriorityBookRequestNode* next;

    PriorityBookRequestNode(int sID, const std::string& sName,
                            int bID, const std::string& bTitle,
                            int prio, PriorityBookRequestNode* nxt = nullptr)
        : studentID(sID), studentName(sName), bookID(bID),
          bookTitle(bTitle), priority(prio), next(nxt) {}
};

class PriorityBookQueue {
private:
    PriorityBookRequestNode* front;
    PriorityBookRequestNode* rear;
    int count;

    void clear() {
        while (front != nullptr) {
            PriorityBookRequestNode* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
        count = 0;
    }

public:
    PriorityBookQueue() : front(nullptr), rear(nullptr), count(0) {}

    PriorityBookQueue(const PriorityBookQueue& other)
        : front(nullptr), rear(nullptr), count(0) {
        for (PriorityBookRequestNode* curr = other.front; curr != nullptr; curr = curr->next) {
            Add(new PriorityBookRequestNode(curr->studentID, curr->studentName,
                                              curr->bookID, curr->bookTitle,
                                              curr->priority, nullptr));
        }
    }

    PriorityBookQueue& operator=(const PriorityBookQueue& other) {
        if (this == &other) return *this;
        clear();
        for (PriorityBookRequestNode* curr = other.front; curr != nullptr; curr = curr->next) {
            Add(new PriorityBookRequestNode(curr->studentID, curr->studentName,
                                              curr->bookID, curr->bookTitle,
                                              curr->priority, nullptr));
        }
        return *this;
    }

    ~PriorityBookQueue() { clear(); }

    void Add(PriorityBookRequestNode* request) {
        if (request == nullptr) return;
        request->next = nullptr;
        if (front == nullptr) {
            front = rear = request;
        } else if (request->priority < front->priority) {
            request->next = front;
            front = request;
        } else {
            PriorityBookRequestNode* curr = front;
            while (curr->next != nullptr && curr->next->priority <= request->priority) {
                curr = curr->next;
            }
            request->next = curr->next;
            curr->next = request;
            if (request->next == nullptr) rear = request;
        }
        ++count;
    }

    PriorityBookRequestNode* Remove() {
        if (front == nullptr) return nullptr;
        PriorityBookRequestNode* highest = front;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        highest->next = nullptr;
        --count;
        return highest;
    }

    bool IsEmpty() const { return front == nullptr; }
    bool IsNotEmpty() const { return front != nullptr; }
    int Size() const { return count; }

    void PrintQueue() const {
        if (IsEmpty()) {
            std::cout << "Priority request queue is empty.\n";
            return;
        }
        std::cout << "\n--- Urgent Book Request Queue (Highest Priority First) ---\n";
        for (PriorityBookRequestNode* curr = front; curr != nullptr; curr = curr->next) {
            std::cout << "[P" << curr->priority << "] Student: " << curr->studentName
                      << " (ID: " << curr->studentID << ") | Book: " << curr->bookTitle
                      << " (ID: " << curr->bookID << ")\n";
        }
        std::cout << "Total queued requests: " << count << "\n";
    }
};

#endif
