#include <sstream>
#include <iomanip>
#include "book.h"

using namespace std;


Book::Book(const std::string name, double price, int qty,
      const std::string isbn, const std::string author) :
    Product ("book", name, price, qty), isbn_(isbn), author_(author)
{

}

std::set<std::string> Book::keywords() const 
{ 
  std::set<std::string> bookKeywords;
  std::set<std::string> newproductName = parseStringToWords(name_);
  std::set<std::string> newAuthor = parseStringToWords(author_);
  bookKeywords.insert(newproductName.begin(), newproductName.end());
  bookKeywords.insert(isbn_);
  bookKeywords.insert(newAuthor.begin(), newAuthor.end());
  return bookKeywords;
}


std::string Book::displayString () const 
{
  std::stringstream ss;
  ss << name_ << "\n";
  ss <<  "Author: " << author_ << " ISBN: " << isbn_ << "\n"
  << price_ << " " << qty_ << " left." << std::endl;
  return ss.str();
}

void Book::dump(std::ostream& os) const
{
  os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << 
  "\n" << isbn_ << "\n" << author_ << "\n";
}

