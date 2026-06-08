#ifndef NAPI_CPP_DEMO_CALCULATOR_H_
#define NAPI_CPP_DEMO_CALCULATOR_H_

#include <string>

namespace demo {

class Calculator {
 public:
  int Add(int left, int right) const;
  std::string Greet(const std::string& name) const;
};

}  // namespace demo

#endif  // NAPI_CPP_DEMO_CALCULATOR_H_
