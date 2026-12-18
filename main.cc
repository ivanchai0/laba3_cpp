#include <exception>
#include <iostream>

#include "input.h"
#include "tasks.h"

int main() {
  try {
    while (true) {
      std::cout << "\n===== Лабораторная работа №3 (ООП), вариант 3 =====\n"
                << "1 - Имена (задания 1.3, 4.5)\n"
                << "2 - Люди (задания 2.2, 2.3, 4.6)\n"
                << "3 - Города (задание 3.3)\n"
                << "4 - Кот (задание 5.2)\n"
                << "0 - Выход\n";
      switch (lab3::ReadInt("Ваш выбор: ", 0, 4)) {
        case 1:
          lab3::RunNames();
          break;
        case 2:
          lab3::RunPeople();
          break;
        case 3:
          lab3::RunCities();
          break;
        case 4:
          lab3::RunCat();
          break;
        default:
          return 0;
      }
    }
  } catch (const std::exception& error) {
    std::cout << "\nОшибка: " << error.what() << '\n';
    return 1;
  }
}
