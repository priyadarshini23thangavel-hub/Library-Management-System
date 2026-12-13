# Library Management System (C++)

## Project Overview
A beginner-friendly, menu-driven C++ console application for managing library books and members. It supports adding books, registering members, issuing and returning books, and searching by title or author.

## Key Features
- Add books with a unique book ID, title, and author.
- Display all books and their availability.
- Register members with unique member IDs.
- Issue available books to registered members.
- Return issued books.
- Search by full or partial title and author name.
- Save records in text files so data remains after the program closes.

## Concepts Used
C++ structures, vectors, functions, loops, conditional statements, searching algorithms, and file handling (`ifstream` and `ofstream`).

## Files
- `main.cpp` — complete source code.
- `books.txt` — created automatically when book records are saved.
- `members.txt` — created automatically when member records are saved.

## Compile and Run
Compile with a C++ compiler:

```bash
g++ -std=c++11 main.cpp -o library
```

Run on Windows:

```bash
library.exe
```

Run on Linux/macOS:

```bash
./library
```

## Sample Workflow
1. Choose **Add Book** and enter the book details.
2. Choose **Add Member** and register a member.
3. Choose **Issue Book** and enter the book ID and member ID.
4. Choose **Display Books** to check availability.
5. Choose **Return Book** to mark the book available again.
6. Choose **Search Book** to search by title or author.

## Expected Outcome
A functional application that demonstrates basic library operations using structured programming and file handling.

## Limitations
This is a small, beginner-level console project. It stores the current issue status but does not maintain a historical borrowing log or use a database/graphical interface.
