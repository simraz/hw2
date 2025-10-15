#include "mydatastore.h"
//#include 


MyDataStore::MyDataStore() {

}

MyDataStore::~MyDataStore() {
  for (size_t i = 0; i < products_.size(); i++) {
    delete products_[i];
  }
  products_.clear();

  for (size_t i = 0; i < users_.size(); i++) {
    delete users_[i];
  }
  users_.clear();
  
  for (std::map<std::string, Cart*>::iterator it = carts_.begin(); it != carts_.end(); ++it) {
    delete it->second;
}
  carts_.clear();
}

void MyDataStore::addProduct(Product* p) {
  products_.push_back(p);
  std::set<std::string> keys = p->keywords();
  for (std::set<std::string>:: iterator it = keys.begin(); it != keys.end(); ++it) {
    std::string key = convToLower(*it);
    keywordmap_[key].insert(p);
  }
}

void MyDataStore::addUser(User* u) {
  users_.push_back(u);
}


std::vector<Product*> MyDataStore::search(std::vector<std::string>& terms, int type) {
 std::vector<Product*> matchingProducts;
 if(terms.empty()) {
   return matchingProducts;
 }
 std::set<Product*> result;
 //and
 if(type == 0) {
   if (keywordmap_.find(terms[0]) == keywordmap_.end()) {
           return matchingProducts;
       }
   result = keywordmap_[terms[0]];
   for (size_t i = 1; i < terms.size(); i++) {
     if (keywordmap_.find(terms[i]) == keywordmap_.end()) {
       result.clear();
       break;
   }
   result = setIntersection(result, keywordmap_[terms[i]]);
   }
 }
 //or
 else if (type == 1) {
   result.clear();
   for (size_t i = 0; i < terms.size(); i++) {
     if (keywordmap_.find(terms[i]) != keywordmap_.end()) {
       result = setUnion(result, keywordmap_[terms[i]]);
     }
   }
 }
 //convert set result to vector
 for (std::set<Product*>::iterator it = result.begin(); it != result.end(); ++it) {
   matchingProducts.push_back(*it);
 }
 return matchingProducts;
}

void MyDataStore::dump(std::ostream& ofile) {
  //dump products
  ofile << "<products>" << "\n";
  for (size_t i = 0; i < products_.size(); i++) {
    products_[i]->dump(ofile);
  }
  ofile << "</products>" << "\n";
  
  //dump users
  ofile << "<users>" << "\n";
  for (size_t i = 0; i < users_.size(); i++) {
    users_[i]->dump(ofile);
  }
  ofile << "</users>" << "\n";
}

User* MyDataStore::getUser(std::string& username) {
  std::string lowercaseName = convToLower(username);
  for (size_t i = 0; i < users_.size(); i++) {
    if (lowercaseName == convToLower(users_[i]->getName())) {
      return users_[i];
    }
  }
  return nullptr;
}

bool MyDataStore::validateUser(std::string& username){
  if (username.empty()) {
    std::cout << "Invalid username" << std::endl;
    return false;
  }

  if(getUser(username) == nullptr) {
    std::cout << "Invalid username" << std::endl;
    return false;
  }
  std::string lowercaseName = convToLower(username);
  if (carts_.find(lowercaseName) == carts_.end()){
    carts_[lowercaseName] = new Cart;
  }
  return true;
}

void MyDataStore::addToCart(std::string& username, Product* p) {
  std::string lowercaseName = convToLower(username);
  if(!validateUser(lowercaseName)) {
    return;
  }

  if (p == nullptr) {
    std::cout << "Invalid request" << std::endl;
    return;
  }
  
  carts_[lowercaseName]->addToCart(p);
  
}

void MyDataStore::viewCart(std::string& username) {
  std::string lowercaseName = convToLower(username);
  if(!validateUser(lowercaseName)) {
    return;
  }
  Cart* c = carts_[lowercaseName];
  if (c == nullptr) {
    return;
  }
  c->displayCart();
}


void MyDataStore::buyCart(std::string& username) {
  std::string lowercaseName = convToLower(username);
  if(!validateUser(lowercaseName)) {
    return;
  }
  Cart* c = carts_[lowercaseName];
  User* u = getUser(lowercaseName);

  std::vector<Product*> temp;  

  for(int i = 0; i < c->getProductCount(); i++) {
    Product* p = c->getProductAtIndex(i);
    if (p->getQty() > 0 && u->getBalance() >= p->getPrice()) {
      p->subtractQty(1);
      u->deductAmount(p->getPrice());
    } else {
      temp.push_back(p); 
    }
  }
  c->clear();
  for(size_t i = 0; i < temp.size(); i++) {
    c->addToCart(temp[i]);
  }
}