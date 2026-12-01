#pragma once
#include <string>

class Loan {
private:
    int bookId;
    int memberId;
    std::string issueDate;
    bool returned;

public:
    Loan(int bookId, int memberId, const std::string& issueDate, bool returned = false);
    int getBookId() const;
    int getMemberId() const;
    const std::string& getIssueDate() const;
    bool isReturned() const;
    void markReturned();
    std::string toCSV() const;
};