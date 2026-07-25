#include "LibraryManager.hpp"

#include <algorithm>
#include <chrono>
#include <cctype>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
void rule() {
    std::cout << std::string(82, '-') << '\n';
}

std::string fit(const std::string& value, std::size_t width) {
    if (value.size() <= width) return value;
    return value.substr(0, width - 3) + "...";
}
}

LibraryManager::LibraryManager(std::string dataDirectory)
    : dataDirectory_(std::move(dataDirectory)) {}

int LibraryManager::addBook(std::string title, std::string author, std::string category) {
    const int id = nextBookId_++;
    books_.pushBack({id, std::move(title), std::move(author), std::move(category), true, -1});
    Book* book = books_.find([id](const Book& item) { return item.id == id; });
    bookIndex_.insert(id, book);
    return id;
}

int LibraryManager::addMember(std::string name, std::string email) {
    const int id = nextMemberId_++;
    members_.pushBack({id, std::move(name), std::move(email)});
    Member* member = members_.find([id](const Member& item) { return item.id == id; });
    memberIndex_.insert(id, member);
    return id;
}

bool LibraryManager::removeBook(int bookId) {
    Book* book = findBook(bookId);
    if (!book || !book->available) return false;
    bookIndex_.remove(bookId);
    return books_.removeIf([bookId](const Book& item) { return item.id == bookId; });
}

bool LibraryManager::borrowBook(int bookId, int memberId) {
    Book* book = findBook(bookId);
    if (!book || !book->available || !findMember(memberId)) return false;
    book->available = false;
    book->borrowedBy = memberId;
    loans_.pushBack({bookId, memberId, today(), dateAfterDays(14)});
    return true;
}

bool LibraryManager::returnBook(int bookId) {
    Book* book = findBook(bookId);
    if (!book || book->available) return false;
    book->available = true;
    book->borrowedBy = -1;
    return loans_.removeIf([bookId](const Loan& loan) { return loan.bookId == bookId; });
}

Book* LibraryManager::findBook(int id) {
    Book** result = bookIndex_.find(id);
    return result ? *result : nullptr;
}

Member* LibraryManager::findMember(int id) {
    Member** result = memberIndex_.find(id);
    return result ? *result : nullptr;
}

std::vector<Book*> LibraryManager::searchBooks(const std::string& query) {
    std::vector<Book*> matches;
    const std::string needle = lowercase(query);
    books_.forEach([&](Book& book) {
        const std::string haystack = lowercase(book.title + " " + book.author + " " + book.category);
        if (haystack.find(needle) != std::string::npos) matches.push_back(&book);
    });
    std::sort(matches.begin(), matches.end(), [](const Book* left, const Book* right) {
        return left->title < right->title;
    });
    return matches;
}

void LibraryManager::printCatalog() const {
    std::cout << "\nCATALOG (" << books_.size() << " books)\n";
    rule();
    std::cout << std::left << std::setw(8) << "ID" << std::setw(29) << "TITLE"
              << std::setw(22) << "AUTHOR" << std::setw(13) << "CATEGORY" << "STATUS\n";
    rule();
    books_.forEach([](const Book& book) {
        std::cout << std::left << std::setw(8) << book.id
                  << std::setw(29) << fit(book.title, 27)
                  << std::setw(22) << fit(book.author, 20)
                  << std::setw(13) << fit(book.category, 11)
                  << (book.available ? "Available" : "On loan") << '\n';
    });
}

void LibraryManager::printMembers() const {
    std::cout << "\nMEMBERS (" << members_.size() << " active)\n";
    rule();
    std::cout << std::left << std::setw(8) << "ID" << std::setw(27) << "NAME" << "EMAIL\n";
    rule();
    members_.forEach([](const Member& member) {
        std::cout << std::left << std::setw(8) << member.id
                  << std::setw(27) << fit(member.name, 25) << member.email << '\n';
    });
}

void LibraryManager::printLoans() const {
    std::cout << "\nACTIVE LOANS (" << loans_.size() << ")\n";
    rule();
    std::cout << std::left << std::setw(10) << "BOOK ID" << std::setw(12) << "MEMBER ID"
              << std::setw(16) << "BORROWED" << "DUE\n";
    rule();
    loans_.forEach([](const Loan& loan) {
        std::cout << std::left << std::setw(10) << loan.bookId << std::setw(12)
                  << loan.memberId << std::setw(16) << loan.borrowedOn << loan.dueOn << '\n';
    });
}

void LibraryManager::printSummary() const {
    std::size_t available = 0;
    books_.forEach([&](const Book& book) { if (book.available) ++available; });
    std::cout << "\n  Books: " << books_.size()
              << "   Available: " << available
              << "   On loan: " << loans_.size()
              << "   Members: " << members_.size() << "\n";
}

bool LibraryManager::save() const {
    std::error_code error;
    std::filesystem::create_directories(dataDirectory_, error);
    std::ofstream booksFile(dataDirectory_ + "/books.db");
    std::ofstream membersFile(dataDirectory_ + "/members.db");
    std::ofstream loansFile(dataDirectory_ + "/loans.db");
    if (!booksFile || !membersFile || !loansFile) return false;
    books_.forEach([&](const Book& book) { booksFile << book.serialize() << '\n'; });
    members_.forEach([&](const Member& member) { membersFile << member.serialize() << '\n'; });
    loans_.forEach([&](const Loan& loan) { loansFile << loan.serialize() << '\n'; });
    return true;
}

bool LibraryManager::load() {
    std::ifstream booksFile(dataDirectory_ + "/books.db");
    std::ifstream membersFile(dataDirectory_ + "/members.db");
    std::ifstream loansFile(dataDirectory_ + "/loans.db");
    if (!booksFile || !membersFile) return false;

    books_.clear();
    members_.clear();
    loans_.clear();
    std::string line;
    while (std::getline(booksFile, line)) {
        auto fields = split(line, '|');
        if (fields.size() != 6) continue;
        Book book{std::stoi(fields[0]), fields[1], fields[2], fields[3],
                  fields[4] == "1", std::stoi(fields[5])};
        nextBookId_ = std::max(nextBookId_, book.id + 1);
        books_.pushBack(std::move(book));
    }
    while (std::getline(membersFile, line)) {
        auto fields = split(line, '|');
        if (fields.size() != 3) continue;
        Member member{std::stoi(fields[0]), fields[1], fields[2]};
        nextMemberId_ = std::max(nextMemberId_, member.id + 1);
        members_.pushBack(std::move(member));
    }
    if (loansFile) {
        while (std::getline(loansFile, line)) {
            auto fields = split(line, '|');
            if (fields.size() == 4)
                loans_.pushBack({std::stoi(fields[0]), std::stoi(fields[1]), fields[2], fields[3]});
        }
    }
    rebuildIndexes();
    return true;
}

void LibraryManager::seedDemoData() {
    if (!books_.empty()) return;
    addBook("The Creative Act", "Rick Rubin", "Arts");
    addBook("Tomorrow, and Tomorrow, and Tomorrow", "Gabrielle Zevin", "Fiction");
    addBook("The Design of Everyday Things", "Don Norman", "Design");
    addBook("The Midnight Library", "Matt Haig", "Fiction");
    addBook("Sapiens", "Yuval Noah Harari", "History");
    addBook("Atomic Habits", "James Clear", "Self Growth");
    addMember("Maya Chen", "maya.chen@example.com");
    addMember("Theo Martin", "theo.martin@example.com");
    addMember("Leila Ahmed", "leila.ahmed@example.com");
    borrowBook(1002, 501);
    borrowBook(1004, 502);
}

void LibraryManager::rebuildIndexes() {
    bookIndex_ = HashTable<int, Book*>{};
    memberIndex_ = HashTable<int, Member*>{};
    books_.forEach([&](Book& book) { bookIndex_.insert(book.id, &book); });
    members_.forEach([&](Member& member) { memberIndex_.insert(member.id, &member); });
}

std::vector<std::string> LibraryManager::split(const std::string& line, char delimiter) {
    std::vector<std::string> fields;
    std::stringstream input(line);
    std::string field;
    while (std::getline(input, field, delimiter)) fields.push_back(field);
    return fields;
}

std::string LibraryManager::lowercase(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char character) { return static_cast<char>(std::tolower(character)); });
    return value;
}

std::string LibraryManager::today() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &time);
#else
    localtime_r(&time, &local);
#endif
    std::ostringstream out;
    out << std::put_time(&local, "%Y-%m-%d");
    return out.str();
}

std::string LibraryManager::dateAfterDays(int days) {
    const auto future = std::chrono::system_clock::now() + std::chrono::hours(24 * days);
    const std::time_t time = std::chrono::system_clock::to_time_t(future);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &time);
#else
    localtime_r(&time, &local);
#endif
    std::ostringstream out;
    out << std::put_time(&local, "%Y-%m-%d");
    return out.str();
}
