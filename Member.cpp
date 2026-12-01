#include "Member.h"
#include <sstream>

Member::Member(int id, const std::string& name, const std::string& email)
    : id(id), name(name), email(email) {}

int Member::getId() const { return id; }
const std::string& Member::getName() const { return name; }
const std::string& Member::getEmail() const { return email; }

std::string Member::toCSV() const {
    std::ostringstream out;
    out << id << ',' << name << ',' << email;
    return out.str();
}