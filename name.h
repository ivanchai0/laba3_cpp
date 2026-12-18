#ifndef LAB3_NAME_H_
#define LAB3_NAME_H_

#include <string>

namespace lab3 {

// Имя человека: личное имя, фамилия и отчество (фамилия и отчество могут
// быть не заданы).
class Name {
 public:
  // Имя только с личным именем.
  explicit Name(const std::string& first_name);

  // Имя с личным именем и фамилией.
  Name(const std::string& first_name, const std::string& last_name);

  // Имя со всеми тремя параметрами. Пустая строка означает "не задано".
  Name(const std::string& first_name, const std::string& last_name,
       const std::string& patronymic);

  const std::string& first_name() const { return first_name_; }
  const std::string& last_name() const { return last_name_; }
  const std::string& patronymic() const { return patronymic_; }

  bool HasLastName() const { return !last_name_.empty(); }
  bool HasPatronymic() const { return !patronymic_.empty(); }

  void SetLastName(const std::string& last_name) { last_name_ = last_name; }
  void SetPatronymic(const std::string& patronymic) {
    patronymic_ = patronymic;
  }

  // Строка вида "Фамилия Имя Отчество"; не заданные части пропускаются.
  std::string ToString() const;

  // Выводит имя на экран.
  void print() const;

 private:
  std::string first_name_;
  std::string last_name_;
  std::string patronymic_;
};

}  // namespace lab3

#endif  // LAB3_NAME_H_
