#pragma once
#include <string>

class Member {
private:
    int id;
    std::string name;
    std::string email;

public:
    Member(int id, const std::string& name, const std::string& email);
    int getId() const;
    const std::string& getName() const;
    const std::string& getEmail() const;
    std::string toCSV() const;
};