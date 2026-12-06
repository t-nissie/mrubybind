// constantvmruby.cc binding Constantv class
////
#include <iostream>
#include <mruby.h>
#include <mruby/compile.h>
#include "mrubybind.h"
#include "constantv-class.h"

Constantv* new_constantv(double velocity, double temperature) {
  return new Constantv(velocity, temperature);
}

int main() {
  mrb_state* mrb = mrb_open();

  {
    mrubybind::MrubyBind b(mrb);
    b.bind_class("Constantv", new_constantv);
    b.bind_instance_method("Constantv", "evolve", &Constantv::evolve);
    b.bind_instance_method("Constantv", "to_a",   &Constantv::to_a);
  }
  if (mrb->gc.arena_idx != 0) {
    fprintf(stderr, "Arena increased!\n");
    return EXIT_FAILURE;
  }

  mrb_load_string(mrb,
                  "v10 = Constantv.new(10.0, 25.0)\n"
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
