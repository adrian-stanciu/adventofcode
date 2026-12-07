.PHONY: build run clean

CC=g++
CXXFLAGS=-std=c++23 -O2 -Wall -Wextra -I../../common

build: sol
sol: sol.o
sol.o: sol.cpp ../../common/parser.hpp ../../common/gauss_jordan.hpp

run: sol
	./sol < input

clean:
	rm -f *.o sol

