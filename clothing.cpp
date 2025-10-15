#include <sstream>
#include <iomanip>
#include "clothing.h"

using namespace std;


Clothing::Clothing(const std::string name, double price, int qty,
      const std::string size, const std::string brand) :
    Product ("clothing", name, price, qty), size_(size), brand_(brand)
{

}

std::set<std::string> Clothing::keywords() const 
{ 
  std::set<std::string> clothingKeywords;
  std::set<std::string> newproductName = parseStringToWords(name_);
  std::set<std::string> newBrand = parseStringToWords(brand_);
  clothingKeywords.insert(newproductName.begin(), newproductName.end());
  clothingKeywords.insert(convToLower(size_));
  clothingKeywords.insert(newBrand.begin(), newBrand.end());
  return clothingKeywords;
}


std::string Clothing::displayString () const 
{
  std::stringstream ss;
  ss << name_ << "\n";
  ss <<  "Size: " << size_ << " Brand: " << brand_ << "\n"
  << price_ << " " << qty_ << " left." << std::endl;
  return ss.str();
}

void Clothing::dump(std::ostream& os) const
{
  os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << 
  "\n" << size_ << "\n" << brand_ << "\n";
}

