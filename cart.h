#ifndef CART_H
#define CART_H
#include <string>
#include <vector>
#include <map>
#include "product.h"
#include "user.h"
#include "datastore.h"
#include "util.h"


class Cart {
public:

  void addToCart(Product* p);
  void displayCart();
  void removeFromCart(Product* p);
  int getProductCount();
  Product* getProductAtIndex(int index);
  void clear();

  private:
    std::vector<Product*> productList;
};

#endif