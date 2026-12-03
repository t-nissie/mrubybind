// constav-class.cc
//
#include <format>
#include "constantv-class.h"

Constantv::Constantv(double velocity, double temperature):
  velocity_(velocity),
  temperature_(temperature)
{}

void Constantv::evolve(double time_step, double temperature)
{
  i_step_ += 1;
  t_      += time_step;
  x_      += time_step * velocity_;
  temperature_ = temperature;
  //return *this; //mrubybind cannot bind "return *this".
}

std::string Constantv::to_a()
{
  return std::format("{:2d}   {:7.3f}   {:6.2f}   {:6.2f}", i_step_, t_, x_, temperature_);
}
