#ifndef LAB3_ROUTE_H_
#define LAB3_ROUTE_H_

#include <string>

namespace lab3 {

class City;

// Путь в другой город: город назначения и стоимость поездки.
class Route {
 public:
  // Город назначения должен существовать дольше, чем путь.
  Route(const City* destination, int cost);

  const City* destination() const { return destination_; }
  int cost() const { return cost_; }

  // Строка вида "название:стоимость".
  std::string ToString() const;

  // Выводит путь на экран.
  void print() const;

 private:
  const City* destination_;
  int cost_;
};

}  // namespace lab3

#endif  // LAB3_ROUTE_H_
