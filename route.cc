#include "route.h"

#include <iostream>
#include <string>

#include "city.h"

namespace lab3 {

Route::Route(const City* destination, int cost)
    : destination_(destination), cost_(cost) {}

std::string Route::ToString() const {
  return destination_->name() + ":" + std::to_string(cost_);
}

void Route::print() const { std::cout << ToString() << '\n'; }

}  // namespace lab3
