// constantvcxx.cc
////
#include <cmath>
#include <iostream>
#include "constantv-class.h"
int main()
{
  auto v10 = Constantv(10.0, 25.0);
  std::cout << v10.report() << std::endl;
  for (auto i=0; i<=3; ++i) {
    std::cout << v10.evolve(std::ldexp(2.0, -i), 25.0).report() << std::endl;
  }
  return 0;
}
