#ifndef LAB3_PERSON_H_
#define LAB3_PERSON_H_

#include <string>

#include "name.h"

namespace lab3 {

// Человек: имя, рост и (необязательно) отец.
class Person {
 public:
  // Только личное имя (строкой) и рост.
  Person(const std::string& first_name, int height);

  // Личное имя, рост и отец: отчество и фамилия берутся у отца.
  Person(const std::string& first_name, int height, const Person& father);

  // Имя в виде объекта Name и рост.
  Person(const Name& name, int height);

  // Имя в виде объекта Name, рост и отец. Не заданные отчество и фамилия
  // берутся у отца.
  Person(const Name& name, int height, const Person& father);

  int height() const { return height_; }
  bool HasFather() const { return father_ != nullptr; }

  // Назначает отца. Возвращает false, если так сделать нельзя (человек сам
  // себе отец или получится замкнутая цепочка предков). Отец должен
  // существовать дольше, чем этот человек.
  bool SetFather(const Person& father);

  // Имя с учётом отца: недостающие фамилия и отчество берутся у отца.
  Name EffectiveName() const;

  // Строка вида "Имя, рост: N".
  std::string ToString() const;

  // Выводит человека на экран.
  void print() const;

 private:
  // Единственный конструктор, в котором всё присваивается.
  Person(const Name& name, int height, const Person* father);

  // Дописывает в name фамилию и отчество по данным отца.
  static void FillFromFather(Name* name, const Person& father);

  Name name_;
  int height_;
  const Person* father_;
};

}  // namespace lab3

#endif  // LAB3_PERSON_H_
