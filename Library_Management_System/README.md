# Library Management System 

## Folder Structure
```text
Library_Management_System/
├── include/                                 
│   ├── LmsModules.h                        
│   ├── ReturnedBookStack.h                 
│   ├── BookRequestQueue.h                  
│   ├── PriorityBookQueue.h                
│   ├── BookCollectionList.h              
│   ├── CircularBookRotation.h              
│   ├── BorrowingSessionList.h               
│   ├── BookHashTable.h                     
│   └── BookPrerequisiteGraph.h             
├── src/                                     # Subfolder 2: Program files (.cpp) + single main.cpp
│   ├── ConsoleInput.cpp                     # Safe console input helpers (no main)
│   ├── ReturnedBookStack.cpp          
│   ├── BookRequestQueue.cpp          
│   ├── PriorityBookQueue.cpp         
│   ├── BookCollectionList.cpp        
│   ├── CircularBookRotation.cpp      
│   ├── BorrowingSessionList.cpp      
│   ├── BookHashTable.cpp            
│   ├── BookPrerequisiteGraph.cpp     
│   └── main.cpp                             # Single integrated entry point calling all modules
└── README.md                                # Project documentation
```

## Build & Run
From the `Library_Management_System` root directory:
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o library_system
./library_system
```
