// constantvmruby.cc binding ConstantvCXX class
////
#include <mruby.h>
#include <stdlib.h>
#include <mruby/class.h>
#include <mruby/data.h>
#include <mruby/compile.h>
#include <mruby/dump.h>
#include <mruby/variable.h>
#include <mruby/array.h>
#include <mruby/proc.h>
#include <mruby/error.h>
#include <mruby/presym.h>
#include "mrubybind.h"
#include "constantv-class.h"

ConstantvCXX* new_constantv(double velocity, double temperature) {
  return new ConstantvCXX(velocity, temperature);
}

int main(int argc, char **argv)
{
  mrb_state *mrb = mrb_open();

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
                  "class Constantv < ConstantvCXX\n"
                  "  def evolve(time_step: 1.0, temperature: 25.0)\n"
                  "    super(time_step, temperature)\n"
                  "    return self\n"
                  "  end\n"
                  "end\n"
                  );
  if (mrb->exc) {
    mrb_p(mrb, mrb_obj_value(mrb->exc));
    return EXIT_FAILURE;
  }

  int ai = mrb_gc_arena_save(mrb);
  mrb_value ARGV = mrb_ary_new_capa(mrb, argc-2);
  mrb_value program_name = mrb_str_new_cstr(mrb, argv[1]);
  // argv[0] will be "./constantvmruby".

  mrb_define_global_const(mrb, "PROGRAM_NAME", program_name);
  mrb_gv_set(mrb, mrb_intern_lit(mrb, "$0"), program_name);
  for (int i = 2; i < argc; i++) {
    mrb_ary_push(mrb, ARGV, mrb_str_new_cstr(mrb, argv[i]));
  }
  mrb_define_global_const(mrb, "ARGV", ARGV);

  mrb_ccontext* cxt = mrb_ccontext_new(mrb); // to detect errors in the script
  mrb_ccontext_filename(mrb, cxt, argv[1]);  // set the script filename
  FILE* file = fopen(argv[1], "r");
  mrb_value val = mrb_load_detect_file_cxt(mrb, file, cxt);
  fclose(file);

  // Check the error
  int error_n = 0;
  mrb_gc_arena_restore(mrb, ai);
  mrb_ccontext_free(mrb, cxt);
  if (mrb->exc) {
    MRB_EXC_CHECK_EXIT(mrb, mrb->exc);
    if (!mrb_undef_p(val)) mrb_print_error(mrb);   // report the error
  }

  mrb_close(mrb);
  return error_n;
}
