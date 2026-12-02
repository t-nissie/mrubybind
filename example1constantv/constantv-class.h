// constav-class.h
////
#pragma once
#include <string>
class Constantv
{
 private:
  double  _velocity;
  double  _temperature;
  double  _t=0.0;
  double  _x=0.0;
  int     _i_step=0;

 public:
  Constantv(double velocity, double temperature);
  Constantv& evolve(double time_step, double temperature);
  std::string const report();
};
