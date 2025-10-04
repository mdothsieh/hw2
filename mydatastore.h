#ifndef MYDATASTORE_H
#define MYDATASTORE_H

#include <vector>
#include <map>
#include <set>
#include "datastore.h"

class MyDataStore : public DataStore {
public:
  MyDataStore();
  virtual ~MyDataStore();


  void addProduct(Product* p);
  void addUser(User* u);
  std::vector<Product*> search(std::vector<std::string>& terms, int type);
  void dump(std::ostream& ofile);


  void addToCart(std::string username, Product* product);
  void viewCart(std::string username);
  void buyCart(std::string username);

private:
  std::vector<Product*> products;  // List of all products
  std::vector<User*> users;        // List of all 
  std::map<std::string, std::set<Product*>> keywordIndex;
  std::map<std::string, std::vector<Product*>> carts;
};

#endif