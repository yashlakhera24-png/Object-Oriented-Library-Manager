#include "Library.h"
#include <iostream>
#include <limits>
#include <string>

int main() {
    Library library;
    int choice;

    do {
        std::cout << "\n===== OBJECT-ORIENTED LIBRARY MANAGER =====\n"
                  << "1. View all books\n2. View members\n3. Search books\n"
                  << "4. View available books\n5. Add a book\n6. Add a member\n"
                  << "7. Issue a book\n8. Return a book\n0. Exit\nChoose: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter a valid number.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) library.showBooks();
        else if (choice == 2) library.showMembers();
        else if (choice == 3) {
            std::string key;
            std::cout << "Enter title or author keyword: ";
            std::getline(std::cin, key);
            library.searchBooks(key);
        } else if (choice == 4) library.showAvailableBooks();
        else if (choice == 5) {
            int id; std::string title, author;
            std::cout << "Book ID: "; std::cin >> id;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Title: "; std::getline(std::cin, title);
            std::cout << "Author: "; std::getline(std::cin, author);
            std::cout << (library.addBook(Book(id, title, author)) ?
                "Book added.\n" : "That book ID already exists.\n");
        } else if (choice == 6) {
            int id; std::string name, email;
            std::cout << "Member ID: "; std::cin >> id;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Name: "; std::getline(std::cin, name);
            std::cout << "Email: "; std::getline(std::cin, email);
            std::cout << (library.addMember(Member(id, name, email)) ?
                "Member added.\n" : "That member ID already exists.\n");
        } else if (choice == 7) {
            int bookId, memberId; std::string date;
            std::cout << "Book ID: "; std::cin >> bookId;
            std::cout << "Member ID: "; std::cin >> memberId;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Issue date (YYYY-MM-DD): "; std::getline(std::cin, date);
            library.issueBook(bookId, memberId, date);
        } else if (choice == 8) {
            int bookId, memberId;
            std::cout << "Book ID: "; std::cin >> bookId;
            std::cout << "Member ID: "; std::cin >> memberId;
            library.returnBook(bookId, memberId);
        } else if (choice != 0) std::cout << "Invalid choice.\n";
    } while (choice != 0);

    std::cout << "Data saved. Goodbye!\n";
    return 0;
}