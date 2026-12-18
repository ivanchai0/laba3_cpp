#ifndef LAB3_INPUT_H_
#define LAB3_INPUT_H_

#include <string>

namespace lab3 {

// Читает строку с клавиатуры. Бросает std::runtime_error, если ввод закрыт.
std::string ReadLine(const std::string& prompt);

// Читает непустую строку (пробелы по краям убираются), пока ввод не верный.
std::string ReadName(const std::string& prompt);

// Читает целое число из диапазона [min, max], пока ввод не верный.
int ReadInt(const std::string& prompt, int min, int max);

}  // namespace lab3

#endif  // LAB3_INPUT_H_
