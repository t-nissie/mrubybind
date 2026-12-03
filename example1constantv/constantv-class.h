// constav-class.h
////
#pragma once
#include <string>
class Constantv
{
 private:
  double  velocity_;
  double  temperature_;
  double  t_      = 0.0;
  double  x_      = 0.0;
  int     i_step_ = 0;

 public:
  Constantv(double velocity, double temperature);
  void evolve(double time_step, double temperature);
  std::string to_a();
};
