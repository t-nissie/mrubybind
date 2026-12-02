// constav-class.cc
//
#include <cstdio>
#include <string>
#include "constantv-class.h"

Constantv::Constantv(double velocity, double temperature):
  _velocity(velocity),
  _temperature(temperature)
{}

Constantv& Constantv::evolve(double time_step, double temperature)
{
  _i_step+=1;
  _x+=time_step*_velocity;
  _temperature=temperature;
  return *this;
}

std::string const Constantv::report()
{
  char buf[64];
  snprintf(buf, sizeof(buf), "%2i   %7.3f   %6.2f   %6.2f", _i_step, _t, _x, _temperature);
  return std::string(buf);
}
