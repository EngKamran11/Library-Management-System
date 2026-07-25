# Library Management System

A portfolio-ready C++17 console application for cataloguing books, registering
members, issuing and returning books, and searching the collection.

## DSA and OOP concepts

- Custom singly linked list for books, members, and active loans
- Custom separate-chaining hash table for average **O(1)** ID lookup
- Linear substring search across title, author, and category
- STL sorting for alphabetized search results
- Encapsulated `LibraryManager` service and domain models
- File persistence for books, members, and loans
- RAII and explicit ownership in the linked-list implementation

## Project structure

```text
library-management-system/
├── include/
│   ├── HashTable.hpp
│   ├── LibraryManager.hpp
│   ├── LinkedList.hpp
│   └── Models.hpp
├── src/
│   ├── LibraryManager.cpp
│   └── main.cpp
├── data/                 # Created automatically on first run
├── CMakeLists.txt
└── README.md
```

## Build and run

Using CMake:

```bash
cmake -S . -B build
cmake --build build
./build/library
```

Using g++ directly:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude \
  src/main.cpp src/LibraryManager.cpp -o library
./library
```

On first run, the application seeds a small demo catalog. All changes are
saved in the `data` directory when you choose **Save and exit**.

## Core operations and complexity

| Operation | Data structure | Average complexity |
|---|---|---:|
| Find book/member by ID | Hash table | O(1) |
| Add book/member | Linked list + hash table | O(1) |
| Search by text | Linked list traversal | O(n) |
| Return/remove a book | Linked list traversal | O(n) |
| Sort search results | Vector + comparison sort | O(k log k) |
