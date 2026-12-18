#include "tasks.h"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "cat.h"
#include "city.h"
#include "input.h"
#include "name.h"
#include "person.h"

namespace lab3 {

namespace {

using People = std::vector<std::unique_ptr<Person>>;
using Cities = std::vector<std::unique_ptr<City>>;

constexpr int kMinHeight = 1;
constexpr int kMaxHeight = 300;
constexpr int kMaxCost = 1000;

// Читает имя в виде объекта Name (один из трёх способов).
Name ReadNameObject() {
  std::cout << "Как задать имя: 1 - только имя, 2 - имя и фамилия, "
               "3 - имя, фамилия и отчество\n";
  const int kind = ReadInt("Ваш выбор: ", 1, 3);
  const std::string first = ReadName("Личное имя: ");
  if (kind == 1) {
    return Name(first);
  }
  const std::string last = ReadName("Фамилия: ");
  if (kind == 2) {
    return Name(first, last);
  }
  return Name(first, last, ReadName("Отчество: "));
}

// Выводит пронумерованный список людей.
void ShowPeople(const People& people) {
  for (std::size_t i = 0; i < people.size(); ++i) {
    std::cout << i + 1 << ". ";
    people[i]->print();
  }
}

// Предлагает выбрать человека из непустого списка.
Person* ChoosePerson(const People& people, const std::string& prompt) {
  ShowPeople(people);
  const int number = ReadInt(prompt, 1, static_cast<int>(people.size()));
  return people[number - 1].get();
}

// Создаёт человека одним из четырёх способов.
void CreatePerson(People* people) {
  std::cout << "Способ создания:\n"
               "1 - имя строкой и рост\n"
               "2 - имя строкой, рост и отец\n"
               "3 - имя объектом Name и рост\n"
               "4 - имя объектом Name, рост и отец\n";
  const int way = ReadInt("Ваш выбор: ", 1, 4);
  const bool with_father = (way == 2 || way == 4);
  if (with_father && people->empty()) {
    std::cout << "Сначала создайте человека, который станет отцом.\n";
    return;
  }

  std::unique_ptr<Person> person;
  if (way <= 2) {
    const std::string first = ReadName("Имя: ");
    const int height = ReadInt("Рост, см: ", kMinHeight, kMaxHeight);
    if (way == 1) {
      person = std::make_unique<Person>(first, height);
    } else {
      const Person* father = ChoosePerson(*people, "Номер отца: ");
      person = std::make_unique<Person>(first, height, *father);
    }
  } else {
    const Name name = ReadNameObject();
    const int height = ReadInt("Рост, см: ", kMinHeight, kMaxHeight);
    if (way == 3) {
      person = std::make_unique<Person>(name, height);
    } else {
      const Person* father = ChoosePerson(*people, "Номер отца: ");
      person = std::make_unique<Person>(name, height, *father);
    }
  }
  std::cout << "Создан: ";
  person->print();
  people->push_back(std::move(person));
}

// Назначает отца уже созданному человеку.
void AssignFather(const People& people) {
  if (people.size() < 2) {
    std::cout << "Нужно хотя бы два человека.\n";
    return;
  }
  Person* child = ChoosePerson(people, "Номер ребёнка: ");
  const Person* father = ChoosePerson(people, "Номер отца: ");
  if (child->SetFather(*father)) {
    std::cout << "Готово: ";
    child->print();
  } else {
    std::cout << "Так нельзя: человек не может быть отцом самому себе или "
                 "своему предку.\n";
  }
}

// Ищет город по названию.
City* FindCity(const Cities& cities, const std::string& name) {
  for (const std::unique_ptr<City>& city : cities) {
    if (city->name() == name) {
      return city.get();
    }
  }
  return nullptr;
}

// Добавляет новый город.
void AddCity(Cities* cities) {
  const std::string name = ReadName("Название города: ");
  if (FindCity(*cities, name) != nullptr) {
    std::cout << "Такой город уже есть.\n";
    return;
  }
  cities->push_back(std::make_unique<City>(name));
  std::cout << "Город добавлен.\n";
}

// Добавляет путь между двумя городами (в одну или в обе стороны).
void AddRoute(const Cities& cities, bool both_ways) {
  City* from = FindCity(cities, ReadName("Из города: "));
  City* to = FindCity(cities, ReadName("В город: "));
  if (from == nullptr || to == nullptr) {
    std::cout << "Ошибка: такого города нет. Сначала добавьте его.\n";
    return;
  }
  const int cost = ReadInt("Стоимость поездки: ", 1, kMaxCost);
  bool added = from->AddRoute(to, cost);
  if (both_ways) {
    added = to->AddRoute(from, cost) && added;
  }
  std::cout << (added ? "Путь добавлен.\n"
                      : "Ошибка: такой путь уже есть или город совпадает.\n");
}

}  // namespace

void RunNames() {
  std::cout << "\n=== Имена (задания 1.3 и 4.5) ===\n"
            << "Примеры: Клеопатра; Пушкин Александр Сергеевич; "
               "Маяковский Владимир.\n"
            << "Не заданные части в строку не попадают.\n";
  std::vector<Name> names;
  while (true) {
    std::cout << "\n1 - создать имя, 2 - показать все имена, 0 - назад\n";
    const int choice = ReadInt("Ваш выбор: ", 0, 2);
    if (choice == 0) {
      return;
    }
    if (choice == 1) {
      names.push_back(ReadNameObject());
      std::cout << "Создано имя: ";
      names.back().print();
    } else if (names.empty()) {
      std::cout << "Имён пока нет.\n";
    } else {
      for (const Name& name : names) {
        name.print();
      }
    }
  }
}

void RunPeople() {
  std::cout << "\n=== Люди (задания 2.2, 2.3 и 4.6) ===\n"
            << "Пример 2.3: создайте Чудов Иван, Чудов Пётр и Борис, "
               "назначьте Ивана отцом Петра, а Петра отцом Бориса.\n"
            << "Пример 4.6: Лев (170); Пушкин Сергей (168, отец Лев); "
               "Александр (167, отец Сергей).\n";
  People people;
  while (true) {
    std::cout << "\n1 - создать человека, 2 - назначить отца, "
                 "3 - показать всех, 0 - назад\n";
    const int choice = ReadInt("Ваш выбор: ", 0, 3);
    if (choice == 0) {
      return;
    }
    if (choice == 1) {
      CreatePerson(&people);
    } else if (choice == 2) {
      AssignFather(people);
    } else if (people.empty()) {
      std::cout << "Людей пока нет.\n";
    } else {
      ShowPeople(people);
    }
  }
}

void RunCities() {
  std::cout << "\n=== Города (задание 3.3) ===\n"
            << "Схема с рис. 2: A<->B:5, A->F:1, F->B:1, F<->E:2, B<->C:3, "
               "C<->D:4, D->E:2, A<->D:6.\n";
  Cities cities;
  while (true) {
    std::cout << "\n1 - добавить город, 2 - путь в одну сторону, "
                 "3 - путь в обе стороны, 4 - показать города, 0 - назад\n";
    const int choice = ReadInt("Ваш выбор: ", 0, 4);
    if (choice == 0) {
      return;
    }
    if (choice == 1) {
      AddCity(&cities);
    } else if (choice == 2 || choice == 3) {
      AddRoute(cities, choice == 3);
    } else if (cities.empty()) {
      std::cout << "Городов пока нет.\n";
    } else {
      for (const std::unique_ptr<City>& city : cities) {
        city->print();
      }
    }
  }
}

void RunCat() {
  std::cout << "\n=== Кот (задание 5.2) ===\n";
  const Cat cat(ReadName("Имя кота: "));
  cat.print();
  while (true) {
    std::cout << "\n1 - мяукнуть один раз, 2 - мяукнуть N раз, "
                 "3 - показать кота, 0 - назад\n";
    const int choice = ReadInt("Ваш выбор: ", 0, 3);
    if (choice == 0) {
      return;
    }
    if (choice == 1) {
      cat.Meow();
    } else if (choice == 2) {
      cat.Meow(ReadInt("Сколько раз (1..50): ", 1, 50));
    } else {
      cat.print();
    }
  }
}

}  // namespace lab3
