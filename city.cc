#include "city.h"

#include <iostream>
#include <string>

namespace lab3 {

City::City(const std::string& name) : name_(name) {}

bool City::AddRoute(const City* destination, int cost) {
  if (destination == this) {
    return false;
  }
  for (const Route& route : routes_) {
    if (route.destination() == destination) {
      return false;
    }
  }
  routes_.push_back(Route(destination, cost));
  return true;
}

std::string City::ToString() const {
  std::string result = name_ + " -> ";
  if (routes_.empty()) {
    return result + "(путей нет)";
  }
  for (std::size_t i = 0; i < routes_.size(); ++i) {
    if (i > 0) {
      result += ", ";
    }
    result += routes_[i].ToString();
  }
  return result;
}

void City::print() const { std::cout << ToString() << '\n'; }

}  // namespace lab3
