#-*-Makefile-*-
# Usage: make check MRUBY=../../mruby/mruby
##
#MRUBY=../../mruby/mruby
MRUBY_LIB=-L $(MRUBY)/build/host/lib -lmruby

MRUBYBIND_SRCDIR=..
MRUBYBIND_OBJ=mrubybind.o

CXX=g++
CXXFLAGS=-std=c++20 -Wall -Wextra -O1
CPPFLAGS=-I $(MRUBY)/build/host/include -I ..
LDFLAGS=-L/opt/homebrew/Cellar/gcc/16.2.0/lib/gcc/current   # It required only on emacs

all: constantvcxx constantvmruby

mrubybind.o: $(MRUBYBIND_SRCDIR)/mrubybind.cc $(MRUBYBIND_SRCDIR)/mrubybind.h
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c -o $@ $<

constantvcxx:   constantv-class.o constantvcxx.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

constantvmruby: constantv-class.o constantvmruby.o mrubybind.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(MRUBY_LIB)

constantvcxx.o:    constantv-class.h
constantv-class.o: constantv-class.h

clean:
	rm -f *.o constantvcxx constantvmruby

constantvmruby.out: v10.constantv constantvmruby Makefile
	./$< 10.0 25.0 | egrep -v 'BEGIN|END' | tee $@

constantvcxx.out: constantvcxx Makefile
	./$< 10.0 25.0 | egrep -v 'BEGIN|END' | tee $@

check: constantvcxx.out constantvmruby.out
	diff -u $^ && echo -e "\033[1;32mCHECK EXAMPLE1CONSTANTV SUCCEEDED!\033[0;39m"
