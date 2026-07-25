#include "LibraryManager.hpp"

#include <iostream>
#include <limits>
#include <string>

namespace {
int readNumber(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a valid number.\n";
    }
}

std::string readText(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

void menu() {
    std::cout << "\n"
              << "  1. View catalog       5. Borrow book\n"
              << "  2. Search books       6. Return book\n"
              << "  3. Add book           7. View active loans\n"
              << "  4. Register member    8. View members\n"
              << "  9. Save and exit\n\n";
}
}

int main() {
    LibraryManager library;
    if (!library.load()) {
        library.seedDemoData();
        library.save();
    }

    std::cout << "\n============================================================\n"
              << "  FOLIO  /  LIBRARY MANAGEMENT SYSTEM\n"
              << "  Cataloguing, members, borrowing, returns and fast search\n"
              << "============================================================\n";

    bool running = true;
    while (running) {
        library.printSummary();
        menu();
        switch (readNumber("  Select an option: ")) {
            case 1:
                library.printCatalog();
                break;
            case 2: {
                const auto matches = library.searchBooks(readText("Search title, author, or category: "));
                std::cout << "\nFound " << matches.size() << " matching book(s):\n";
                for (const Book* book : matches)
                    std::cout << "  [" << book->id << "] " << book->title << " — " << book->author
                              << "  (" << (book->available ? "Available" : "On loan") << ")\n";
                break;
            }
            case 3: {
                const std::string title = readText("Title: ");
                const std::string author = readText("Author: ");
                const std::string category = readText("Category: ");
                if (title.empty() || author.empty()) {
                    std::cout << "Title and author are required.\n";
                } else {
                    std::cout << "Book added with ID " << library.addBook(title, author, category) << ".\n";
                }
                break;
            }
            case 4: {
                const std::string name = readText("Member name: ");
                const std::string email = readText("Email: ");
                if (name.empty() || email.empty()) {
                    std::cout << "Name and email are required.\n";
                } else {
                    std::cout << "Member registered with ID " << library.addMember(name, email) << ".\n";
                }
                break;
            }
            case 5: {
                const int bookId = readNumber("Book ID: ");
                const int memberId = readNumber("Member ID: ");
                std::cout << (library.borrowBook(bookId, memberId)
                    ? "Book issued successfully for 14 days.\n"
                    : "Unable to issue. Check IDs and availability.\n");
                break;
            }
            case 6: {
                const int bookId = readNumber("Book ID: ");
                std::cout << (library.returnBook(bookId)
                    ? "Book returned successfully.\n"
                    : "That book is not currently on loan.\n");
                break;
            }
            case 7:
                library.printLoans();
                break;
            case 8:
                library.printMembers();
                break;
            case 9:
                library.save();
                running = false;
                break;
            default:
                std::cout << "Choose an option from 1 to 9.\n";
        }
    }

    std::cout << "\nLibrary data saved. Goodbye!\n";
    return 0;
}
