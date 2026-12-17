CXX = g++
CXXFLAGS = -std=c++17 -O2
SRC = $(wildcard *.cpp)
HDR = $(wildcard *.h)

# doctest antraste (brew install doctest)
DOCTEST_INC ?= $(shell brew --prefix 2>/dev/null)/include
TEST_SRC = tests/test_studentas.cpp skaiciavimai.cpp rikiavimas.cpp filtering.cpp clock.cpp

all: main_list main_vector

main_list: $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(SRC) -o main_list

main_vector: $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) -DUSE_VECTOR $(SRC) -o main_vector

testai_list: $(TEST_SRC) $(HDR)
	$(CXX) $(CXXFLAGS) -I$(DOCTEST_INC) $(TEST_SRC) -o testai_list

testai_vector: $(TEST_SRC) $(HDR)
	$(CXX) $(CXXFLAGS) -DUSE_VECTOR -I$(DOCTEST_INC) $(TEST_SRC) -o testai_vector

test: testai_list testai_vector
	./testai_list
	./testai_vector

docs:
	rm -rf doxygen
	doxygen Doxyfile

clean:
	rm -f main_list main_vector testai_list testai_vector nerdai_* nelaimingi_*

.PHONY: all test docs clean
