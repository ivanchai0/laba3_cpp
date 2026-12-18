#include "input.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace lab3 {

namespace {

// Убирает пробелы и табуляции в начале и в конце строки.
std::string Trim(const std::string& text) {
  const std::size_t begin = text.find_first_not_of(" \t");
  if (begin == std::string::npos) {
    return "";
  }
  const std::size_t end = text.find_last_not_of(" \t");
  return text.substr(begin, end - begin + 1);
}

}  // namespace

std::string ReadLine(const std::string& prompt) {
  std::cout << prompt;
  std::string line;
  if (!std::getline(std::cin, line)) {
    throw std::runtime_error("Ввод прерван.");
  }
  return line;
}

std::string ReadName(const std::string& prompt) {
  while (true) {
    const std::string line = Trim(ReadLine(prompt));
    if (!line.empty()) {
      return line;
    }
    std::cout << "Ошибка: строка не должна быть пустой.\n";
  }
}

int ReadInt(const std::string& prompt, int min, int max) {
  while (true) {
    std::istringstream stream(ReadLine(prompt));
    int value = 0;
    // после числа не должно остаться лишних символов
    if (stream >> value && (stream >> std::ws).eof() && value >= min &&
        value <= max) {
      return value;
    }
    std::cout << "Ошибка: введите целое число от " << min << " до " << max
              << ".\n";
  }
}

}  // namespace lab3
