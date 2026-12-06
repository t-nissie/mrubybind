// constantvcxx.cc
////
#include <cmath>
#include <iostream>
#include "constantv-class.h"
int main(int argc, char *argv[])
{
  if (argc!=3) {
    std::cerr << __FILE__ << ":" << __LINE__ << ":"
              << " requires two command line arguments." << std::endl;
    exit(1);
  }
  std::cout << "#BEGIN " << argv[0] << std::endl;
  std::cout << "#i     t         x        T" << std::endl;
  auto v10 = ConstantvCXX(std::stod(argv[1]), std::stod(argv[2]));
  std::cout << v10.to_a() << std::endl;
  for (auto i=0; i<=3; ++i) {
    v10.evolve(std::ldexp(2.0, -i), 25.0);
    std::cout << v10.to_a() << std::endl;
  }
  v10.evolve(0.125, 30.0);
  std::cout << v10.to_a() << std::endl;
  std::cout << "#END   " << argv[0] << std::endl;
  return 0;
}
