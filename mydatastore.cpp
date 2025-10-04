#include "mydatastore.h"
#include <iostream>
#include <map>
#include <set>
#include "util.h"

using namespace std;

MyDataStore::MyDataStore() {

}

MyDataStore::~MyDataStore() {
  // delete all products
  for(size_t i = 0; i < products.size(); i++) {
      delete products[i];
  }
  
  // delete all users
  for(size_t i = 0; i < users.size(); i++) {
      delete users[i];
  }
}

void MyDataStore::addProduct(Product* p) {
  products.push_back(p);  
  set<string> keywords = p->keywords();
  for(set<string>::iterator it = keywords.begin(); it != keywords.end(); ++it) {
      keywordIndex[*it].insert(p);
  }
}

void MyDataStore::addUser(User* u) {
  users.push_back(u);   
}

vector<Product*> MyDataStore::search(vector<string>& terms, int type) {
  vector<Product*> results;
  
  if(terms.empty()) {
      return results;
  }
  
  set<Product*> productSet;
  string firstTerm = convToLower(terms[0]);
  
  if(keywordIndex.find(firstTerm) != keywordIndex.end()) {
      productSet = keywordIndex[firstTerm];
  }
  
  if(type == 0) {
      for(size_t i = 1; i < terms.size(); i++) {
          string term = convToLower(terms[i]);
          if(keywordIndex.find(term) != keywordIndex.end()) {
              productSet = setIntersection(productSet, keywordIndex[term]);
          } else {
              productSet.clear();
              break;
          }
      }
  }
  else if(type == 1) {
    for(size_t i = 1; i < terms.size(); i++) {
      string term = convToLower(terms[i]);
        if(keywordIndex.find(term) != keywordIndex.end()) {
          set<Product*> termProducts = keywordIndex[term];
          productSet = setUnion(productSet, termProducts);
        }
    }
  }
  
  for(set<Product*>::iterator it = productSet.begin(); it != productSet.end(); ++it) {
      results.push_back(*it);
  }
  
  return results;
}

void MyDataStore::dump(ostream& ofile) {
  // products section
  ofile << "<products>" << endl;
  for(size_t i = 0; i < products.size(); i++) {
      products[i]->dump(ofile);
  }
  ofile << "</products>" << endl;
  
  // users section
  ofile << "<users>" << endl;
  for(size_t i = 0; i < users.size(); i++) {
      ofile << users[i]->getName() << " ";
      ofile << users[i]->getBalance() << " ";
      ofile << "0" << endl;
  }
  ofile << "</users>" << endl;
}

void MyDataStore::addToCart(string username, Product* product) {
  cout << "ADD command: " << username << " added product" << endl;
}

void MyDataStore::viewCart(string username) {
  cout << "VIEWCART command: " << username << " viewed cart" << endl;
}

void MyDataStore::buyCart(string username) {
  cout << "BUYCART command: " << username << " bought cart" << endl;
}