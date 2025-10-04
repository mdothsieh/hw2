#include "movie.h"
#include "util.h"

Movie::Movie(const std::string name, double price, int qty, 
             const std::string genre, const std::string rating) 
    : Product("movie", name, price, qty), genre_(genre), rating_(rating) {
}

std::set<std::string> Movie::keywords() const {
    std::set<std::string> keys;
    
    // Add keywords from name
    std::set<std::string> nameWords = parseStringToWords(name_);
    keys.insert(nameWords.begin(), nameWords.end());
    
    // Add genre as keyword
    keys.insert(genre_);
    
    return keys;
}

std::string Movie::displayString() const {
    return name_ + "\nGenre: " + genre_ + " Rating: " + rating_ + "\n" + 
           std::to_string(price_) + " " + std::to_string(qty_) + " left.";
}

void Movie::dump(std::ostream& os) const {
    os << "movie" << std::endl;
    os << name_ << std::endl;
    os << price_ << std::endl;
    os << qty_ << std::endl;
    os << genre_ << std::endl;
    os << rating_ << std::endl;
}
