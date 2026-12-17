#include "LmsModules.h"
#include <iostream>

using namespace std;

void runLab10PrerequisiteGraph(BookPrerequisiteGraph& prereqGraph) {
    int choice;
    do {
        cout << "\n--- Module 10: Book & Course Prerequisite Graph (DAG) ---\n"
             << "1. Display Reading Prerequisite Graph\n"
             << "2. View Registered Books / Subjects\n"
             << "3. Add New Book / Subject Node\n"
             << "4. Add Directed Prerequisite (CREATE)\n"
             << "5. Update Prerequisite Link (UPDATE)\n"
             << "6. Remove Prerequisite Link (DELETE)\n"
             << "7. Back\n";
        choice = lmsReadInt("Choose: ");
        if (cin.eof() && choice == -1) return;

        switch (choice) {
        case 1:
            prereqGraph.displayGraph();
            break;
        case 2:
            prereqGraph.displaySubjects();
            break;
        case 3: {
            if (prereqGraph.getSubjectCount() >= MAX_LMS_SUBJECTS) {
                cout << "Maximum subject capacity (" << MAX_LMS_SUBJECTS << ") reached.\n";
                break;
            }
            string title = lmsReadLine("Enter Book / Subject Title: ");
            if (prereqGraph.addSubject(title)) {
                cout << "Added subject [" << (prereqGraph.getSubjectCount() - 1) << "] " << title << ".\n";
            } else {
                cout << "Could not add subject.\n";
            }
            break;
        }
        case 4: {
            prereqGraph.displaySubjects();
            int from = lmsReadInt("Prerequisite Book Index (From): ");
            int to = lmsReadInt("Next Recommended Book Index (To): ");
            if (prereqGraph.addPrerequisite(from, to)) {
                cout << "Added prerequisite: " << prereqGraph.getSubjectTitle(from)
                     << " -> " << prereqGraph.getSubjectTitle(to) << ".\n";
            } else {
                cout << "Could not add prerequisite (invalid index, duplicate, or creates a cycle).\n";
            }
            break;
        }
        case 5: {
            prereqGraph.displaySubjects();
            int from = lmsReadInt("Prerequisite Book Index (From): ");
            int oldTo = lmsReadInt("Existing Target Index (Old To): ");
            int newTo = lmsReadInt("New Target Index (New To): ");
            if (prereqGraph.updatePrerequisite(from, oldTo, newTo)) {
                cout << "Prerequisite link updated.\n";
            } else {
                cout << "Could not update prerequisite (not found, duplicate, or creates a cycle).\n";
            }
            break;
        }
        case 6: {
            prereqGraph.displaySubjects();
            int from = lmsReadInt("Prerequisite Book Index (From): ");
            int to = lmsReadInt("Target Book Index (To): ");
            if (prereqGraph.removePrerequisite(from, to)) {
                cout << "Prerequisite link removed.\n";
            } else {
                cout << "Prerequisite link not found.\n";
            }
            break;
        }
        case 7:
            break;
        default:
            cout << "Select 1 to 7.\n";
        }
    } while (choice != 7);
}
