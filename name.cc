#include "name.h"

#include <iostream>
#include <string>

namespace lab3 {

Name::Name(const std::string& first_name) : Name(first_name, "", "") {}

Name::Name(const std::string& first_name, const std::string& last_name)
    : Name(first_name, last_name, "") {}

Name::Name(const std::string& first_name, const std::string& last_name,
           const std::string& patronymic)
    : first_name_(first_name), last_name_(last_name), patronymic_(patronymic) {}

std::string Name::ToString() const {
  std::string result;
  for (const std::string* part : {&last_name_, &first_name_, &patronymic_}) {
    if (part->empty()) {
      continue;
    }
    if (!result.empty()) {
      result += ' ';
    }
    result += *part;
  }
  return result;
}

void Name::print() const { std::cout << ToString() << '\n'; }

}  // namespace lab3
