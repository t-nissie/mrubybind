// constantvmruby.cc binding ConstantvCXX class
////
#include <iostream>
#include <mruby.h>
#include <mruby/compile.h>
#include "mrubybind.h"
#include "constantv-class.h"

ConstantvCXX* new_constantv(double velocity, double temperature) {
  return new ConstantvCXX(velocity, temperature);
}

int main() {
  mrb_state* mrb = mrb_open();

  {
    mrubybind::MrubyBind b(mrb);
    b.bind_class("ConstantvCXX", new_constantv);
    b.bind_instance_method("ConstantvCXX", "evolve", &ConstantvCXX::evolve);
    b.bind_instance_method("ConstantvCXX", "to_a",   &ConstantvCXX::to_a);
  }
  if (mrb->gc.arena_idx != 0) {
    fprintf(stderr, "Arena increased!\n");
    return EXIT_FAILURE;
  }

  mrb_load_string(mrb,
                  "v10 = ConstantvCXX.new(10.0, 25.0)\n"
                  "v10.evolve(2.0,25.0)\n"
                  "STDOUT << v10.to_a() << \"\\n\"\n"
                  );
  if (mrb->exc) {
    mrb_p(mrb, mrb_obj_value(mrb->exc));
    return EXIT_FAILURE;
  }

  mrb_close(mrb);
  return EXIT_SUCCESS;
}
