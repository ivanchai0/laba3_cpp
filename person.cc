#include "person.h"

#include <iostream>
#include <string>

namespace lab3 {

namespace {

// Проверяет, оканчивается ли строка на suffix.
bool EndsWith(const std::string& text, const std::string& suffix) {
  return text.size() >= suffix.size() &&
         text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0;
}

// Убирает с конца строки suffix и дописывает ending.
std::string Replace(const std::string& text, const std::string& suffix,
                    const std::string& ending) {
  return text.substr(0, text.size() - suffix.size()) + ending;
}

// Строит отчество (мужское) по имени отца: Иван -> Иванович,
// Сергей -> Сергеевич, Игорь -> Игоревич, Никита -> Никитич.
std::string MakePatronymic(const std::string& father_name) {
  if (father_name == "Лев") {
    return "Львович";
  }
  if (father_name == "Павел") {
    return "Павлович";
  }
  if (father_name == "Пётр") {
    return "Петрович";
  }
  for (const char* suffix : {"й", "ь"}) {
    if (EndsWith(father_name, suffix)) {
      return Replace(father_name, suffix, "евич");
    }
  }
  if (EndsWith(father_name, "я")) {
    return Replace(father_name, "я", "ич");
  }
  if (EndsWith(father_name, "а")) {
    return Replace(father_name, "а", "ич");
  }
  return father_name + "ович";
}

}  // namespace

Person::Person(const std::string& first_name, int height)
    : Person(Name(first_name), height) {}

Person::Person(const std::string& first_name, int height, const Person& father)
    : Person(Name(first_name), height, father) {}

Person::Person(const Name& name, int height) : Person(name, height, nullptr) {}

Person::Person(const Name& name, int height, const Person& father)
    : Person(name, height, &father) {}

Person::Person(const Name& name, int height, const Person* father)
    : name_(name), height_(height), father_(father) {
  if (father_ != nullptr) {
    FillFromFather(&name_, *father_);
  }
}

bool Person::SetFather(const Person& father) {
  for (const Person* p = &father; p != nullptr; p = p->father_) {
    if (p == this) {
      return false;
    }
  }
  father_ = &father;
  return true;
}

void Person::FillFromFather(Name* name, const Person& father) {
  const Name father_name = father.EffectiveName();
  if (!name->HasLastName() && father_name.HasLastName()) {
    name->SetLastName(father_name.last_name());
  }
  if (!name->HasPatronymic()) {
    name->SetPatronymic(MakePatronymic(father_name.first_name()));
  }
}

Name Person::EffectiveName() const {
  Name result = name_;
  if (father_ != nullptr) {
    FillFromFather(&result, *father_);
  }
  return result;
}

std::string Person::ToString() const {
  return EffectiveName().ToString() + ", рост: " + std::to_string(height_);
}

void Person::print() const { std::cout << ToString() << '\n'; }

}  // namespace lab3
