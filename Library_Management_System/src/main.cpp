#include "LmsModules.h"
#include <iostream>

using namespace std;

int main() {
    ReturnedBookStack returnedPile;
    BookRequestQueue requestQueue;
    PriorityBookQueue urgentQueue;
    BookCollectionList collection;
    CircularBookRotation featuredCircle;
    BorrowingSessionList borrowingSession;
    BookHashTable hashLookup;
    BookPrerequisiteGraph prereqGraph;

    // Seed sample records across all modules
    returnedPile.Push(new ReturnedBookNode(101, "Data Structures", "Weiss"));
    returnedPile.Push(new ReturnedBookNode(102, "Database Systems", "Elmasri"));

    requestQueue.EnQueue(new BookRequestNode(1, "Ali", 101, "Data Structures"));
    requestQueue.EnQueue(new BookRequestNode(2, "Sara", 102, "Database Systems"));

    urgentQueue.Add(new PriorityBookRequestNode(1, "Ali", 101, "Data Structures", 3));
    urgentQueue.Add(new PriorityBookRequestNode(2, "Ahmed", 102, "Database Systems", 1));

    collection.InsertAt(new CollectionBookNode(103, "Operating Systems"), 0);
    collection.InsertAt(new CollectionBookNode(101, "Data Structures"), 1);

    featuredCircle.InsertAt(new FeaturedBookNode(101, "Data Structures"), 0);
    featuredCircle.InsertAt(new FeaturedBookNode(102, "Database Systems"), 1);
    featuredCircle.InsertAt(new FeaturedBookNode(103, "Operating Systems"), 2);

    borrowingSession.InsertRight(new SessionBookNode(101, "Data Structures"));
    borrowingSession.InsertRight(new SessionBookNode(102, "Database Systems"));

    // Module 9 predefined books (101, 121, 131 collide at index 1)
    hashLookup.Insert(101, "Data Structures", false);
    hashLookup.Insert(102, "Database Systems", false);
    hashLookup.Insert(115, "Operating Systems", false);
    hashLookup.Insert(121, "Artificial Intelligence", false);
    hashLookup.Insert(131, "Web Engineering", false);

    // Module 10 sample directed acyclic prerequisite graph (DAG)
    prereqGraph.addSubject("Programming Fundamentals");
    prereqGraph.addSubject("Data Structures");
    prereqGraph.addSubject("Advanced Algorithms");
    prereqGraph.addSubject("Database Systems");
    prereqGraph.addPrerequisite(0, 1);
    prereqGraph.addPrerequisite(1, 2);
    prereqGraph.addPrerequisite(0, 3);

    int choice;
    do {
        cout << "\n======================================================\n"
             << "     LIBRARY MANAGEMENT SYSTEM (LABS 2-7, 9 & 10)     \n"
             << "======================================================\n"
             << "1. Returned Book Stack (LIFO)\n"
             << "2. Book Request Queue (FIFO)\n"
             << "3. Urgent Book Priority Queue\n"
             << "4. Book Collection Singly Linked List\n"
             << "5. Circular Featured Book Rotation\n"
             << "6. Borrowing Session Doubly Linked List\n"
             << "7. Book Record Hash Table Lookup\n"
             << "8. Book & Course Prerequisite Graph (DAG)\n"
             << "9. Exit\n";
        choice = lmsReadInt("Enter your choice (1-9): ");
        if (cin.eof() && choice == -1) break;

        switch (choice) {
        case 1: runLab02Stack(returnedPile); break;
        case 2: runLab03Queue(requestQueue); break;
        case 3: runLab04PriorityQueue(urgentQueue); break;
        case 4: runLab05CollectionList(collection); break;
        case 5: runLab06CircularRotation(featuredCircle); break;
        case 6: runLab07BorrowingSession(borrowingSession); break;
        case 7: runLab09HashTable(hashLookup); break;
        case 8: runLab10PrerequisiteGraph(prereqGraph); break;
        case 9: cout << "Exiting Library Management System...\n"; break;
        default: cout << "Select a number from 1 to 9.\n";
        }
    } while (choice != 9);

    return 0;
}
