#include "cat.h"

#include <iostream>
#include <string>

namespace lab3 {

Cat::Cat(const std::string& name) : name_(name) {}

void Cat::Meow() const { Meow(1); }

void Cat::Meow(int times) const {
  std::cout << name_ << ": ";
  for (int i = 0; i < times; ++i) {
    if (i > 0) {
      std::cout << '-';
    }
    std::cout << "мяу";
  }
  std::cout << "!\n";
}

std::string Cat::ToString() const { return "кот: " + name_; }

void Cat::print() const { std::cout << ToString() << '\n'; }

}  // namespace lab3
