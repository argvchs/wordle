CXX = g++
CXXFLAGS = -std=c++23 -Wall -Wextra -O3 -march=native
all: build generate
build: generator interactor solver
generate: data.txt
run: data.txt interactor solver
	./interactor
generator: generator.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<
interactor: interactor.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<
solver: solver.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<
data.txt: generator
	./generator
clean:
	rm -f config.txt data.txt generator interactor solver
.PHONY: all build generate run clean
