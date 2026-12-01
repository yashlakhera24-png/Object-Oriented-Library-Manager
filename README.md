# Object-Oriented Library Manager

A beginner-friendly, menu-driven C++17 library management application. It demonstrates classes, encapsulation, STL vectors, searching, issue/return operations, and CSV file persistence.

## Features
- View all books and library members
- Search books by title or author (case-sensitive substring search)
- Show available books
- Add books and members while preventing duplicate IDs
- Issue an available book to an existing member
- Return a book only when an active loan exists for that book/member pair
- Load CSV records at startup and save changes to local CSV files

## Requirements
- A C++17 compiler (GCC 8+, Clang 7+, or a recent MSVC)
- No external libraries

## Build and run

Open a terminal in the project root.

### Linux / macOS / MinGW
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o library_manager
./library_manager
```

### Windows PowerShell (MinGW)
```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o library_manager.exe
.\library_manager.exe
```

Run the program from the project root so it can find the `data` folder. The application creates the folder if it does not exist. CSV files are updated when a book/member is added or a loan changes.

## Data format
- `data/books.csv`: `bookId,title,author,available` (1 = available, 0 = issued)
- `data/members.csv`: `memberId,name,email`
- `data/loans.csv`: `bookId,memberId,issueDate,returned` (1 = returned, 0 = active)

The supplied sample records are fictional. A sample active loan exists for book 103 and member 201.

## Design overview
- **Book** owns book details and availability.
- **Member** owns member identity/contact details.
- **Loan** records which member borrowed which book and whether it has been returned.
- **Library** manages collections and coordinates issue/return/search operations and persistence.
- **main** handles the menu and user input.

## Class diagram
```mermaid
classDiagram
    class Book {
      -int id
      -string title
      -string author
      -bool available
      +getId()
      +getTitle()
      +getAuthor()
      +isAvailable()
      +setAvailable(bool)
      +toCSV()
    }
    class Member {
      -int id
      -string name
      -string email
      +getId()
      +getName()
      +getEmail()
      +toCSV()
    }
    class Loan {
      -int bookId
      -int memberId
      -string issueDate
      -bool returned
      +isReturned()
      +markReturned()
      +toCSV()
    }
    class Library {
      -vector~Book~ books
      -vector~Member~ members
      -vector~Loan~ loans
      +showBooks()
      +showMembers()
      +searchBooks()
      +showAvailableBooks()
      +addBook()
      +addMember()
      +issueBook()
      +returnBook()
    }
    Library o-- Book
    Library o-- Member
    Library o-- Loan
```

## Important limitations
This is a small educational CLI project. CSV fields are comma-separated and are not escaped, so titles/names/emails should not contain commas. Search is case-sensitive. It does not calculate due dates, fines, or enforce borrowing limits. For a larger real-world system, use a CSV library or database and stronger validation.

## Suggested manual test checklist
1. Select `1` and confirm the sample books appear.
2. Select `3`, search `Clean`, and confirm book 102 appears.
3. Select `4` and confirm issued book 103 is not listed.
4. Select `7`, issue available book 101 to member 202, and confirm success.
5. Try issuing book 101 again; it should reject the duplicate active issue.
6. Select `8`, return book 101 for member 202, and confirm success.
7. Exit and restart; confirm the updated book status remains saved.
8. Try unknown book/member IDs and confirm the operation is rejected.
