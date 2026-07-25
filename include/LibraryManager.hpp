#pragma once

#include "HashTable.hpp"
#include "LinkedList.hpp"
#include "Models.hpp"

#include <string>
#include <vector>

class LibraryManager {
    LinkedList<Book> books_;
    LinkedList<Member> members_;
    LinkedList<Loan> loans_;
    HashTable<int, Book*> bookIndex_;
    HashTable<int, Member*> memberIndex_;
    int nextBookId_{1001};
    int nextMemberId_{501};
    std::string dataDirectory_;

    void rebuildIndexes();
    static std::vector<std::string> split(const std::string& line, char delimiter);
    static std::string lowercase(std::string value);
    static std::string today();
    static std::string dateAfterDays(int days);

public:
    explicit LibraryManager(std::string dataDirectory = "data");

    int addBook(std::string title, std::string author, std::string category);
    int addMember(std::string name, std::string email);
    bool removeBook(int bookId);
    bool borrowBook(int bookId, int memberId);
    bool returnBook(int bookId);

    Book* findBook(int id);
    Member* findMember(int id);
    std::vector<Book*> searchBooks(const std::string& query);

    void printCatalog() const;
    void printMembers() const;
    void printLoans() const;
    void printSummary() const;

    bool save() const;
    bool load();
    void seedDemoData();
};
