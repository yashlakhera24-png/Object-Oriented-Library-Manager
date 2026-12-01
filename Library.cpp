#include "Library.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace fs = std::filesystem;

static bool parseInt(const std::string& text, int& value) {
    try {
        size_t used = 0;
        value = std::stoi(text, &used);
        return used == text.size();
    } catch (...) {
        return false;
    }
}

Library::Library(const std::string& directory) : dataDirectory(directory) {
    fs::create_directories(dataDirectory);
    loadBooks();
    loadMembers();
    loadLoans();
}

void Library::loadBooks() {
    std::ifstream in(dataDirectory + "/books.csv");
    std::string line;
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string idText, title, author, availableText;
        if (std::getline(ss, idText, ',') && std::getline(ss, title, ',') &&
            std::getline(ss, author, ',') && std::getline(ss, availableText)) {
            int id, available;
            if (parseInt(idText, id) && parseInt(availableText, available))
                books.emplace_back(id, title, author, available == 1);
        }
    }
}

void Library::loadMembers() {
    std::ifstream in(dataDirectory + "/members.csv");
    std::string line;
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string idText, name, email;
        if (std::getline(ss, idText, ',') && std::getline(ss, name, ',') && std::getline(ss, email)) {
            int id;
            if (parseInt(idText, id)) members.emplace_back(id, name, email);
        }
    }
}

void Library::loadLoans() {
    std::ifstream in(dataDirectory + "/loans.csv");
    std::string line;
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string bookText, memberText, date, returnedText;
        if (std::getline(ss, bookText, ',') && std::getline(ss, memberText, ',') &&
            std::getline(ss, date, ',') && std::getline(ss, returnedText)) {
            int bookId, memberId, returned;
            if (parseInt(bookText, bookId) && parseInt(memberText, memberId) &&
                parseInt(returnedText, returned))
                loans.emplace_back(bookId, memberId, date, returned == 1);
        }
    }
}

void Library::saveBooks() const {
    std::ofstream out(dataDirectory + "/books.csv", std::ios::trunc);
    for (const auto& book : books) out << book.toCSV() << '\n';
}
void Library::saveMembers() const {
    std::ofstream out(dataDirectory + "/members.csv", std::ios::trunc);
    for (const auto& member : members) out << member.toCSV() << '\n';
}
void Library::saveLoans() const {
    std::ofstream out(dataDirectory + "/loans.csv", std::ios::trunc);
    for (const auto& loan : loans) out << loan.toCSV() << '\n';
}

void Library::showBooks() const {
    std::cout << "\nID\tTitle\t\tAuthor\t\tStatus\n";
    for (const auto& b : books)
        std::cout << b.getId() << '\t' << b.getTitle() << "\t\t" << b.getAuthor()
                  << "\t\t" << (b.isAvailable() ? "Available" : "Issued") << '\n';
}
void Library::showMembers() const {
    std::cout << "\nID\tName\t\tEmail\n";
    for (const auto& m : members)
        std::cout << m.getId() << '\t' << m.getName() << "\t\t" << m.getEmail() << '\n';
}
void Library::searchBooks(const std::string& keyword) const {
    bool found = false;
    for (const auto& b : books) {
        if (b.getTitle().find(keyword) != std::string::npos ||
            b.getAuthor().find(keyword) != std::string::npos) {
            std::cout << b.getId() << " | " << b.getTitle() << " | " << b.getAuthor()
                      << " | " << (b.isAvailable() ? "Available" : "Issued") << '\n';
            found = true;
        }
    }
    if (!found) std::cout << "No matching books found.\n";
}
void Library::showAvailableBooks() const {
    bool found = false;
    for (const auto& b : books) if (b.isAvailable()) {
        std::cout << b.getId() << " | " << b.getTitle() << " | " << b.getAuthor() << '\n';
        found = true;
    }
    if (!found) std::cout << "No books are currently available.\n";
}
bool Library::addBook(const Book& book) {
    for (const auto& b : books) if (b.getId() == book.getId()) return false;
    books.push_back(book); saveBooks(); return true;
}
bool Library::addMember(const Member& member) {
    for (const auto& m : members) if (m.getId() == member.getId()) return false;
    members.push_back(member); saveMembers(); return true;
}
bool Library::issueBook(int bookId, int memberId, const std::string& date) {
    Book* selectedBook = nullptr;
    bool memberExists = false;
    for (auto& b : books) if (b.getId() == bookId) selectedBook = &b;
    for (const auto& m : members) if (m.getId() == memberId) memberExists = true;
    if (!selectedBook) { std::cout << "Book ID not found.\n"; return false; }
    if (!memberExists) { std::cout << "Member ID not found.\n"; return false; }
    if (!selectedBook->isAvailable()) { std::cout << "Book is already issued.\n"; return false; }
    selectedBook->setAvailable(false);
    loans.emplace_back(bookId, memberId, date, false);
    saveBooks(); saveLoans();
    std::cout << "Book issued successfully.\n";
    return true;
}
bool Library::returnBook(int bookId, int memberId) {
    for (auto& loan : loans) {
        if (loan.getBookId() == bookId && loan.getMemberId() == memberId && !loan.isReturned()) {
            loan.markReturned();
            for (auto& book : books) if (book.getId() == bookId) book.setAvailable(true);
            saveBooks(); saveLoans();
            std::cout << "Book returned successfully.\n";
            return true;
        }
    }
    std::cout << "No active loan found for these IDs.\n";
    return false;
}