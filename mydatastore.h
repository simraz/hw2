#ifndef MYDATASTORE_H
#define MYDATASTORE_H
#include <string>
#include <set>
#include <vector>
#include <map>
#include "product.h"
#include "user.h"
#include "datastore.h"
#include "util.h"
#include "cart.h"

class MyDataStore : public DataStore{
public:
    
  MyDataStore();
  ~MyDataStore();

  void addProduct(Product* p);
  void addUser(User* u);
  std::vector<Product*> search(std::vector<std::string>& terms, int type);
  void dump(std::ostream& ofile);  
  void addToCart(std::string& username, Product* p);
  void viewCart(std::string& username);
  void buyCart(std::string& username);
  User* getUser(std::string& username);
  

  private:
    std::vector<Product*> products_;
    std::vector<User*> users_;
    std::map<std::string, std::set<Product*>> keywordmap_;
    std::map<std::string, Cart*> carts_;
    bool validateUser(std::string& username);
};

#endif
