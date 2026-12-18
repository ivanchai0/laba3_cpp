#ifndef LAB3_CAT_H_
#define LAB3_CAT_H_

#include <string>

namespace lab3 {

// Кот с именем, который умеет мяукать.
class Cat {
 public:
  // Кота нельзя создать без имени.
  explicit Cat(const std::string& name);

  const std::string& name() const { return name_; }

  // Мяукает один раз: "Имя: мяу!".
  void Meow() const;

  // Мяукает times раз: "Имя: мяу-мяу-...-мяу!".
  void Meow(int times) const;

  // Строка вида "кот: Имя".
  std::string ToString() const;

  // Выводит кота на экран.
  void print() const;

 private:
  std::string name_;
};

}  // namespace lab3

#endif  // LAB3_CAT_H_
