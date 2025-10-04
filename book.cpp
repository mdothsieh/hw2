#include "book.h"
#include "util.h"

Book::Book(const std::string name, double price, int qty, 
           const std::string isbn, const std::string author) 
    : Product("book", name, price, qty), isbn_(isbn), author_(author) {
}

std::set<std::string> Book::keywords() const {
    std::set<std::string> keys;
    
    // Add keywords from name
    std::set<std::string> nameWords = parseStringToWords(name_);
    keys.insert(nameWords.begin(), nameWords.end());
    
    // Add keywords from author
    std::set<std::string> authorWords = parseStringToWords(author_);
    keys.insert(authorWords.begin(), authorWords.end());
    
    // Add ISBN as keyword
    keys.insert(isbn_);
    
    return keys;
}

std::string Book::displayString() const {
    return name_ + "\nAuthor: " + author_ + " ISBN: " + isbn_ + "\n" + 
           std::to_string(price_) + " " + std::to_string(qty_) + " left.";
}

void Book::dump(std::ostream& os) const {
    os << "book" << std::endl;
    os << name_ << std::endl;
    os << price_ << std::endl;
    os << qty_ << std::endl;
    os << isbn_ << std::endl;
    os << author_ << std::endl;
}