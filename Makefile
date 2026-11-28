# Makefile - Airport Gate & Flight Turnaround Manager
#   make          build ./airport
#   make test     build and run the unit tests
#   make trace    print the priority-queue worked trace
#   make clean    remove build output

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -O2 -Iinclude

APP_SRC  := $(filter-out src/main.cpp,$(wildcard src/*.cpp))
HEADERS  := $(wildcard include/*.h include/*.tpp)

all: airport

airport: $(APP_SRC) src/main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(APP_SRC) src/main.cpp -o $@

tests/run_tests: $(APP_SRC) tests/test_main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(APP_SRC) tests/test_main.cpp -o $@

test: tests/run_tests
	./tests/run_tests

tests/heap_trace: tests/heap_trace.cpp src/TimeHM.cpp src/Types.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) tests/heap_trace.cpp src/TimeHM.cpp src/Types.cpp -o $@

trace: tests/heap_trace
	./tests/heap_trace

clean:
	rm -f airport airport.exe tests/run_tests tests/run_tests.exe tests/heap_trace tests/heap_trace.exe

.PHONY: all test trace clean
