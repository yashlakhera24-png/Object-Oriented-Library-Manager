#pragma once
#include <string>

class Book {
private:
    int id;
    std::string title;
    std::string author;
    bool available;

public:
    Book(int id, const std::string& title, const std::string& author, bool available = true);
    int getId() const;
    const std::string& getTitle() const;
    const std::string& getAuthor() const;
    bool isAvailable() const;
    void setAvailable(bool value);
    std::string toCSV() const;
};