#include "clothing.h"
#include "util.h"

Clothing::Clothing(const std::string name, double price, int qty, 
                   const std::string size, const std::string brand) 
    : Product("clothing", name, price, qty), size_(size), brand_(brand) {
}

std::set<std::string> Clothing::keywords() const {
    std::set<std::string> keys;
    
    // Add keywords from name
    std::set<std::string> nameWords = parseStringToWords(name_);
    keys.insert(nameWords.begin(), nameWords.end());
    
    // Add keywords from brand
    std::set<std::string> brandWords = parseStringToWords(brand_);
    keys.insert(brandWords.begin(), brandWords.end());
    
    return keys;
}

std::string Clothing::displayString() const {
    return name_ + "\nSize: " + size_ + " Brand: " + brand_ + "\n" + 
           std::to_string(price_) + " " + std::to_string(qty_) + " left.";
}

void Clothing::dump(std::ostream& os) const {
    os << "clothing" << std::endl;
    os << name_ << std::endl;
    os << price_ << std::endl;
    os << qty_ << std::endl;
    os << size_ << std::endl;
    os << brand_ << std::endl;
}