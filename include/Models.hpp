#pragma once

#include <iomanip>
#include <sstream>
#include <string>

struct Book {
    int id{};
    std::string title;
    std::string author;
    std::string category;
    bool available{true};
    int borrowedBy{-1};

    std::string serialize() const {
        std::ostringstream out;
        out << id << '|' << title << '|' << author << '|' << category << '|'
            << available << '|' << borrowedBy;
        return out.str();
    }
};

struct Member {
    int id{};
    std::string name;
    std::string email;

    std::string serialize() const {
        std::ostringstream out;
        out << id << '|' << name << '|' << email;
        return out.str();
    }
};

struct Loan {
    int bookId{};
    int memberId{};
    std::string borrowedOn;
    std::string dueOn;

    std::string serialize() const {
        std::ostringstream out;
        out << bookId << '|' << memberId << '|' << borrowedOn << '|' << dueOn;
        return out.str();
    }
};
