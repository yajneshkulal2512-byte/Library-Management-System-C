# Library Management System in C

A menu-driven, console-based Library Management System written in C. It helps a librarian manage book records: add, view, search, issue, return and delete books. All data is saved in a file, so records are kept even after the program is closed.

> First-semester engineering project built to practice core C programming concepts.

## Features

- Add new books (ID, title, author) with duplicate ID check
- View all books with their status (Available / Issued)
- Search books by title or author
- Issue a book to a student (name is recorded)
- Return a book
- Delete a book
- Permanent storage using file handling (`books.dat`)
- Input validation and a simple menu interface

## Concepts Used

- Structures (`struct`)
- Functions and modular code
- File handling (`fopen`, `fread`, `fwrite`, `fseek`, `remove`, `rename`)
- String handling (`strcpy`, `strstr`, `strcspn`)
- Loops, `switch-case` and conditional statements

## How to Run

1. Install a C compiler (GCC / MinGW / Code::Blocks).
2. Clone this repository:
   ```
   git clone https://github.com/yajneshkulal2512-byte/Library-Management-System-C.git
   cd Library-Management-System-C
   ```
3. Compile:
   ```
   gcc library.c -o library
   ```
4. Run:
   ```
   ./library        (Linux / macOS)
   library.exe      (Windows)
   ```

## Menu

```
===== LIBRARY MANAGEMENT SYSTEM =====
1. Add Book
2. View All Books
3. Search Book
4. Issue Book
5. Return Book
6. Delete Book
0. Exit
```

## Sample Output

```
ID     Title                     Author               Status     Issued To
---------------------------------------------------------------------------
101    C Programming             Dennis Ritchie       Issued     Rahul
102    DSA                       Karumanchi           Available  -
```

## Future Improvements

- Admin login with password
- Due dates and fine calculation
- Edit book details
- Sort books by title or ID

## What I Learned

- Designing a program with structs and functions
- Reading and writing records using binary files
- Handling user input safely and validating it

## Author

**Yajnesh**
First-Year B.Tech Student
GitHub: https://github.com/yajneshkulal2512-byte