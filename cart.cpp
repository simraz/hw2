#include "cart.h"
using namespace std;

void Cart::addToCart(Product* p) {
  productList.push_back(p);
}


void Cart::displayCart() {
  for(size_t i = 0; i < productList.size(); i++)  {
    cout << "Item " << (i + 1) << endl;
    cout << productList[i]->displayString() << "\n";
  }
}

void Cart::removeFromCart(Product* p) {
  std::vector<Product*>::iterator it;
  for (it = productList.begin(); it != productList.end(); ++it) {
   if(*it == p) {
    break;
    }
  }
   if(it != productList.end()) {
    productList.erase(it);
  }
}

int Cart::getProductCount() {
  return productList.size();
}

Product* Cart::getProductAtIndex(int index) {
  return productList[index];
}

void Cart::clear() {
  productList.clear();
}