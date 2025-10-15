#include <sstream>
#include <iomanip>
#include "movie.h"

using namespace std;

Movie::Movie(const std::string name, double price, int qty,
      const std::string genre, const std::string rating) :
    Product ("movie", name, price, qty), genre_(genre), rating_(rating)
{

}

std::set<std::string> Movie::keywords() const 
{ 
  std::set<std::string> movieKeywords;
  std::set<std::string> newproductName = parseStringToWords(name_);
  movieKeywords.insert(newproductName.begin(), newproductName.end());
  movieKeywords.insert(convToLower(rating_));
  movieKeywords.insert(convToLower(genre_));
  return movieKeywords;
}


std::string Movie::displayString () const 
{
  std::stringstream ss;
  ss << name_ << "\n";
  ss <<  "Genre: " << genre_ << " Rating: " << rating_ << "\n"
  << price_ << " " << qty_ << " left." << std::endl;
  return ss.str();
}

void Movie::dump(std::ostream& os) const
{
  os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << 
  "\n" << genre_ << "\n" << rating_ << "\n";
}

