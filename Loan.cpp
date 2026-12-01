#include "Loan.h"
#include <sstream>

Loan::Loan(int bookId, int memberId, const std::string& issueDate, bool returned)
    : bookId(bookId), memberId(memberId), issueDate(issueDate), returned(returned) {}

int Loan::getBookId() const { return bookId; }
int Loan::getMemberId() const { return memberId; }
const std::string& Loan::getIssueDate() const { return issueDate; }
bool Loan::isReturned() const { return returned; }
void Loan::markReturned() { returned = true; }

std::string Loan::toCSV() const {
    std::ostringstream out;
    out << bookId << ',' << memberId << ',' << issueDate << ',' << (returned ? 1 : 0);
    return out.str();
}