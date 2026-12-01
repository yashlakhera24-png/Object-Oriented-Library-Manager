#include "Book.h"
#include <sstream>

Book::Book(int id, const std::string& title, const std::string& author, bool available)
    : id(id), title(title), author(author), available(available) {}

int Book::getId() const { return id; }
const std::string& Book::getTitle() const { return title; }
const std::string& Book::getAuthor() const { return author; }
bool Book::isAvailable() const { return available; }
void Book::setAvailable(bool value) { available = value; }

std::string Book::toCSV() const {
    std::ostringstream out;
    out << id << ',' << title << ',' << author << ',' << (available ? 1 : 0);
    return out.str();
}