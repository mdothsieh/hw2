#include "mydatastore.h"
#include <iostream>
#include "util.h"

using namespace std;

MyDataStore::MyDataStore() {
}

MyDataStore::~MyDataStore() {
    // remove all products
    for(size_t i = 0; i < products.size(); i++) {
        delete products[i];
    }
    
    
    // remove all users
    for(size_t i = 0; i < users.size(); i++) {
        delete users[i];
    }
}

void MyDataStore::addProduct(Product* p) {
    products.push_back(p);
    
    // add product to keyword index
    set<string> keywords = p->keywords();
    for(string word : keywords) {
        keywordIndex[word].insert(p);
    }
}

void MyDataStore::addUser(User* u) {
    users.push_back(u);
    // create empty cart 
    carts[u->getName()] = vector<Product*>();
}

vector<Product*> MyDataStore::search(vector<string>& terms, int type) {
    vector<Product*> results;
    
    if(terms.empty()) return results;
    
    set<Product*> foundProducts;
    
    // start with first term
    string firstTerm = convToLower(terms[0]);
    if(keywordIndex.count(firstTerm)) {
        foundProducts = keywordIndex[firstTerm];
    }
    
    // and search (all terms must match)
    if(type == 0) {
        for(size_t i = 1; i < terms.size(); i++) {
            string term = convToLower(terms[i]);
            if(keywordIndex.count(term)) {
                foundProducts = setIntersection(foundProducts, keywordIndex[term]);
            } else {
                foundProducts.clear();
                break;
            }
        }
    }
    // or search (any term can match)
    else if(type == 1) {
        for(size_t i = 1; i < terms.size(); i++) {
            string term = convToLower(terms[i]);
            if(keywordIndex.count(term)) {
                set<Product*> termProducts = keywordIndex[term];
                foundProducts = setUnion(foundProducts, termProducts);
            }
        }
    }
    
    // convert to vector
    for(Product* p : foundProducts) {
        results.push_back(p);
    }
    
    return results;
}

void MyDataStore::dump(ostream& ofile) {
    ofile << "<products>" << endl;
    for(Product* p : products) {
        p->dump(ofile);
    }
    ofile << "</products>" << endl;
    
    ofile << "<users>" << endl;
    for(User* u : users) {
        u->dump(ofile);
    }
    ofile << "</users>" << endl;
}

void MyDataStore::addToCart(string username, Product* product) {
    // Find user
    User* user = nullptr;
    for(User* u : users) {
        if(convToLower(u->getName()) == convToLower(username)) {
            user = u;
            break;
        }
    }
    
    if(user == nullptr) {
        cout << "Invalid username" << endl;
        return;
    }
    
    // add product to users cart
    carts[user->getName()].push_back(product);
}

void MyDataStore::viewCart(string username) {
    // find user
    User* user = nullptr;
    for(User* u : users) {
        if(convToLower(u->getName()) == convToLower(username)) {
            user = u;
            break;
        }
    }
    
    if(user == nullptr) {
        cout << "Invalid username" << endl;
        return;
    }
    
    vector<Product*>& cart = carts[user->getName()];
    
    if(cart.empty()) {
        cout << "Cart is empty" << endl;
        return;
    }
    
    // show items from cart
    for(size_t i = 0; i < cart.size(); i++) {
        cout << "Item " << (i + 1) << endl;
        cout << cart[i]->displayString() << endl;
        cout << endl;
    }
}

void MyDataStore::buyCart(string username) {
    // find user
    User* user = nullptr;
    for(User* u : users) {
        if(convToLower(u->getName()) == convToLower(username)) {
            user = u;
            break;
        }
    }
    
    if(user == nullptr) {
        cout << "Invalid username" << endl;
        return;
    }
    
    vector<Product*>& cart = carts[user->getName()];
    vector<Product*> itemsLeft; // Items that couldn't be bought
    
    for(Product* product : cart) {
        // check if item can be bought
        bool canBuy = (product->getQty() > 0) && (user->getBalance() >= product->getPrice());
        
        if(canBuy) {
            // buy item
            product->subtractQty(1);
            user->deductAmount(product->getPrice());
        } else {
            // keep item in cart
            itemsLeft.push_back(product);
        }
    }
    
    // update cart
    cart = itemsLeft;
}