#pragma once
#include "Book.h"
#include "Member.h"
#include "Loan.h"
#include <string>
#include <vector>

class Library {
private:
    std::vector<Book> books;
    std::vector<Member> members;
    std::vector<Loan> loans;
    std::string dataDirectory;

    void loadBooks();
    void loadMembers();
    void loadLoans();
    void saveBooks() const;
    void saveMembers() const;
    void saveLoans() const;

public:
    explicit Library(const std::string& directory = "data");
    void showBooks() const;
    void showMembers() const;
    void searchBooks(const std::string& keyword) const;
    void showAvailableBooks() const;
    bool addBook(const Book& book);
    bool addMember(const Member& member);
    bool issueBook(int bookId, int memberId, const std::string& date);
    bool returnBook(int bookId, int memberId);
};