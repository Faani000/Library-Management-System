# Library Management System — Hash Table Book Lookup & Borrowing Session

A menu-driven C++ console application combining **Lab 09: Hashing and Hash Tables (Part A)** for fast Book ID record lookup with the **Lab 07: Doubly Linked List** borrowing session.

## Features

### Hash Table Book Record Lookup (Lab 09 Part A)
1. **Insert New Book** — Accepts a positive Book ID and title, computes `h(key) = key % 10`, prevents duplicate IDs, and handles collisions via separate chaining.
2. **Search Book by ID** — Computes the bucket index directly and searches only that bucket's linked list.
3. **Delete Book by ID** — Removes a book node from the head, middle, or end of a collision chain while preserving linked-list connections.
4. **Display All Hash Table Indexes** — Prints all 10 array buckets (`0`–`9`), showing chained book records or `NULL` for empty indexes.
5. **Borrowing Session (Doubly Linked List)** — Accesses the Lab 07 forward/backward borrowing-session manager.
6. **Exit** — Releases all dynamically allocated memory via destructors.

Starter catalog entries preloaded at startup (demonstrating collisions at index `1`):
- `101` — Data Structures (`101 % 10 = 1`)
- `102` — Database Systems (`102 % 10 = 2`)
- `115` — Operating Systems (`115 % 10 = 5`)
- `121` — Artificial Intelligence (`121 % 10 = 1`, collides with `101`)
- `131` — Web Engineering (`131 % 10 = 1`, collides with `101` & `121`)

## Project structure

```text
Library Management System/
├── Header Files/
│   ├── doubly_linked_list.h
│   ├── hash_table.h
│   ├── input.h
│   └── menu.h
├── Program Files/
│   ├── doubly_linked_list.cpp
│   ├── hash_table.cpp
│   ├── index.cpp
│   ├── input.cpp
│   └── menu.cpp
├── library.exe
└── README.md
```

## Build and run

### Windows (PowerShell, MinGW g++)

Run these commands from the `Library Management System` directory:

```powershell
$sources = Get-ChildItem -Path 'Program Files' -Filter *.cpp | ForEach-Object { $_.FullName }
g++ -std=c++11 -Wall -Wextra -I 'Header Files' $sources -o library.exe
if ($LASTEXITCODE -eq 0) { .\library.exe }
```

### Linux/macOS

```bash
g++ -std=c++11 -Wall -Wextra -I "Header Files" "Program Files"/*.cpp -o library
./library
```

## Hash table design

- **Table size:** `TABLE_SIZE = 10` (fixed-size array of `BookNode*` bucket heads)
- **Hash function:** `h(key) = key % 10`
- **Collision resolution:** Separate chaining using singly linked lists (`BookNode`)
- **Time complexity:** $O(1)$ average-case insert, search, and delete; $O(n)$ worst-case when all keys collide into one bucket.
