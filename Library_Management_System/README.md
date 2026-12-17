# Library Management System (Labs 02-07, Module 9 & Module 10)

## Folder Structure
```text
Library_Management_System/
├── include/                                 # Subfolder 1: Header files only (.h)
│   ├── LmsModules.h                         # Shared declarations for all Module modules
│   ├── ReturnedBookStack.h                  # Module 2: LIFO Stack
│   ├── BookRequestQueue.h                   # Module 3: FIFO Queue
│   ├── PriorityBookQueue.h                  # Module 4: Priority Queue
│   ├── BookCollectionList.h                 # Module 5: Singly Linked List
│   ├── CircularBookRotation.h               # Module 6: Circular Linked List
│   ├── BorrowingSessionList.h               # Module 7: Doubly Linked List
│   ├── BookHashTable.h                      # Module 9: Hash Table (Separate Chaining)
│   └── BookPrerequisiteGraph.h              # Module 10: Directed Acyclic Graph (DAG)
├── src/                                     # Subfolder 2: Program files (.cpp) + single main.cpp
│   ├── ConsoleInput.cpp                     # Safe console input helpers (no main)
│   ├── Lab02_ReturnedBookStack.cpp          # Module 2 module functions (no main)
│   ├── Lab03_BookRequestQueue.cpp           # Module 3 module functions (no main)
│   ├── Lab04_PriorityBookQueue.cpp          # Module 4 module functions (no main)
│   ├── Lab05_BookCollectionList.cpp         # Module 5 module functions (no main)
│   ├── Lab06_CircularBookRotation.cpp       # Module 6 module functions (no main)
│   ├── Lab07_BorrowingSessionList.cpp       # Module 7 module functions (no main)
│   ├── Lab09_BookHashTable.cpp              # Module 9 module functions (no main)
│   ├── Lab10_BookPrerequisiteGraph.cpp      # Module 10 module functions (no main)
│   └── main.cpp                             # Single integrated entry point calling all modules
└── README.md                                # Project documentation
```

## Build & Run
From the `Library_Management_System` root directory:
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o library_system
./library_system
```
