#ifndef BOOK_PREREQUISITE_GRAPH_H
#define BOOK_PREREQUISITE_GRAPH_H

#include <iostream>
#include <string>

const int MAX_LMS_SUBJECTS = 10;

struct PrerequisiteEdgeNode {
    int nextSubject;
    PrerequisiteEdgeNode* next;

    PrerequisiteEdgeNode(int subj, PrerequisiteEdgeNode* nxt = nullptr)
        : nextSubject(subj), next(nxt) {}
};

class BookPrerequisiteGraph {
private:
    std::string subjectTitles[MAX_LMS_SUBJECTS];
    PrerequisiteEdgeNode* adjList[MAX_LMS_SUBJECTS];
    int subjectCount;

    bool isValidSubject(int idx) const {
        return idx >= 0 && idx < subjectCount;
    }

    bool hasPath(int start, int target, bool visited[]) const {
        if (start == target) return true;
        visited[start] = true;
        for (PrerequisiteEdgeNode* curr = adjList[start]; curr != nullptr; curr = curr->next) {
            if (!visited[curr->nextSubject] && hasPath(curr->nextSubject, target, visited)) {
                return true;
            }
        }
        return false;
    }

    void clear() {
        for (int i = 0; i < MAX_LMS_SUBJECTS; ++i) {
            PrerequisiteEdgeNode* curr = adjList[i];
            while (curr != nullptr) {
                PrerequisiteEdgeNode* nxt = curr->next;
                delete curr;
                curr = nxt;
            }
            adjList[i] = nullptr;
        }
        subjectCount = 0;
    }

public:
    BookPrerequisiteGraph() : subjectCount(0) {
        for (int i = 0; i < MAX_LMS_SUBJECTS; ++i) {
            adjList[i] = nullptr;
            subjectTitles[i] = "";
        }
    }

    BookPrerequisiteGraph(const BookPrerequisiteGraph& other) : subjectCount(0) {
        for (int i = 0; i < MAX_LMS_SUBJECTS; ++i) {
            adjList[i] = nullptr;
            subjectTitles[i] = "";
        }
        subjectCount = other.subjectCount;
        for (int i = 0; i < subjectCount; ++i) {
            subjectTitles[i] = other.subjectTitles[i];
            PrerequisiteEdgeNode* curr = other.adjList[i];
            PrerequisiteEdgeNode* tail = nullptr;
            while (curr != nullptr) {
                PrerequisiteEdgeNode* copyNode = new PrerequisiteEdgeNode(curr->nextSubject);
                if (adjList[i] == nullptr) adjList[i] = tail = copyNode;
                else { tail->next = copyNode; tail = copyNode; }
                curr = curr->next;
            }
        }
    }

    BookPrerequisiteGraph& operator=(const BookPrerequisiteGraph& other) {
        if (this == &other) return *this;
        clear();
        subjectCount = other.subjectCount;
        for (int i = 0; i < subjectCount; ++i) {
            subjectTitles[i] = other.subjectTitles[i];
            PrerequisiteEdgeNode* curr = other.adjList[i];
            PrerequisiteEdgeNode* tail = nullptr;
            while (curr != nullptr) {
                PrerequisiteEdgeNode* copyNode = new PrerequisiteEdgeNode(curr->nextSubject);
                if (adjList[i] == nullptr) adjList[i] = tail = copyNode;
                else { tail->next = copyNode; tail = copyNode; }
                curr = curr->next;
            }
        }
        return *this;
    }

    ~BookPrerequisiteGraph() { clear(); }

    int getSubjectCount() const { return subjectCount; }

    std::string getSubjectTitle(int index) const {
        return isValidSubject(index) ? subjectTitles[index] : "Unknown";
    }

    bool addSubject(const std::string& title) {
        if (title.empty() || subjectCount >= MAX_LMS_SUBJECTS) return false;
        subjectTitles[subjectCount] = title;
        adjList[subjectCount] = nullptr;
        ++subjectCount;
        return true;
    }

    bool addPrerequisite(int from, int to) {
        if (!isValidSubject(from) || !isValidSubject(to) || from == to) return false;
        for (PrerequisiteEdgeNode* curr = adjList[from]; curr != nullptr; curr = curr->next) {
            if (curr->nextSubject == to) return false;
        }
        // Prevent cycles so the prerequisite graph stays a valid DAG
        bool visited[MAX_LMS_SUBJECTS] = {false};
        if (hasPath(to, from, visited)) return false;

        adjList[from] = new PrerequisiteEdgeNode(to, adjList[from]);
        return true;
    }

    bool updatePrerequisite(int from, int oldTo, int newTo) {
        if (!isValidSubject(from) || !isValidSubject(oldTo) || !isValidSubject(newTo) ||
            from == newTo || oldTo == newTo) {
            return false;
        }
        PrerequisiteEdgeNode* targetNode = nullptr;
        for (PrerequisiteEdgeNode* curr = adjList[from]; curr != nullptr; curr = curr->next) {
            if (curr->nextSubject == newTo) return false;
            if (curr->nextSubject == oldTo) targetNode = curr;
        }
        if (targetNode == nullptr) return false;

        // Temporarily detach old edge to validate cycle-free condition
        int savedOld = targetNode->nextSubject;
        targetNode->nextSubject = -1;
        bool visited[MAX_LMS_SUBJECTS] = {false};
        bool createsCycle = false;
        // Check if newTo can reach from without using the edge being updated
        visited[newTo] = true;
        for (PrerequisiteEdgeNode* curr = adjList[newTo]; curr != nullptr; curr = curr->next) {
            if (curr->nextSubject != -1 && hasPath(curr->nextSubject, from, visited)) {
                createsCycle = true;
                break;
            }
        }
        if (createsCycle) {
            targetNode->nextSubject = savedOld;
            return false;
        }
        targetNode->nextSubject = newTo;
        return true;
    }

    bool removePrerequisite(int from, int to) {
        if (!isValidSubject(from) || !isValidSubject(to)) return false;
        PrerequisiteEdgeNode* curr = adjList[from];
        PrerequisiteEdgeNode* prev = nullptr;
        while (curr != nullptr) {
            if (curr->nextSubject == to) {
                if (prev == nullptr) adjList[from] = curr->next;
                else prev->next = curr->next;
                delete curr;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    void displaySubjects() const {
        if (subjectCount == 0) {
            std::cout << "No course/book subjects registered.\n";
            return;
        }
        std::cout << "\n--- Registered Course / Reading Track Books ---\n";
        for (int i = 0; i < subjectCount; ++i) {
            std::cout << "[" << i << "] " << subjectTitles[i] << "\n";
        }
    }

    void displayGraph() const {
        if (subjectCount == 0) {
            std::cout << "Reading prerequisite graph is empty.\n";
            return;
        }
        std::cout << "\n--- Course & Book Prerequisite Graph (Directed Acyclic Graph) ---\n";
        for (int i = 0; i < subjectCount; ++i) {
            std::cout << "[" << i << "] " << subjectTitles[i] << " -> ";
            PrerequisiteEdgeNode* curr = adjList[i];
            while (curr != nullptr) {
                std::cout << subjectTitles[curr->nextSubject] << " -> ";
                curr = curr->next;
            }
            std::cout << "NULL\n";
        }
    }
};

#endif
