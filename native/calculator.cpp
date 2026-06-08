#include "calculator.h"

namespace demo {

int Calculator::Add(int left, int right) const {
  return left + right;
}

std::string Calculator::Greet(const std::string& name) const {
  return "Hello, " + name + " from C++!";
}

}  // namespace demo
