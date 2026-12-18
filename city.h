#ifndef LAB3_CITY_H_
#define LAB3_CITY_H_

#include <cstddef>
#include <string>
#include <vector>

#include "route.h"

namespace lab3 {

// Город: название и набор путей в другие города.
class City {
 public:
  // Создаёт город без путей.
  explicit City(const std::string& name);

  const std::string& name() const { return name_; }
  std::size_t route_count() const { return routes_.size(); }

  // Добавляет путь в город destination. Возвращает false, если путь в
  // этот город уже есть или город совпадает с текущим.
  bool AddRoute(const City* destination, int cost);

  // Строка вида "A -> B:5, F:1".
  std::string ToString() const;

  // Выводит город и его пути на экран.
  void print() const;

 private:
  std::string name_;
  std::vector<Route> routes_;
};

}  // namespace lab3

#endif  // LAB3_CITY_H_
