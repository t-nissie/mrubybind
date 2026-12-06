// constantvcxx.cc
////
#include <cmath>
#include <iostream>
#include "constantv-class.h"
int main()
{
  auto v10 = ConstantvCXX(10.0, 25.0);
  std::cout << v10.to_a() << std::endl;
  for (auto i=0; i<=3; ++i) {
    v10.evolve(std::ldexp(2.0, -i), 25.0);
    std::cout << v10.to_a() << std::endl;
  }
  return 0;
}
