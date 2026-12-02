#-*-Makefile-*-
##
CXX=g++-16
CXXFLAGS=-std=c++20 -Wall -Wextra -O1
LDFLAGS=-L/opt/homebrew/Cellar/gcc/16.2.0/lib/gcc/current   # It required only on emacs
constantvcxx: constantvcxx.o constantv-class.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
constantvcxx.o:    constantv-class.h
constantv-class.o: constantv-class.h
clean:
	rm -f *.o constantvcxx
