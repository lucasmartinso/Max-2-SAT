CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic

BUILD := build
LIB_SRCS := $(filter-out src/main.cpp,$(wildcard src/*.cpp))
LIB_OBJS := $(LIB_SRCS:src/%.cpp=$(BUILD)/%.o)
TESTES := $(patsubst tests/%.cpp,$(BUILD)/%,$(wildcard tests/*.cpp))

.PHONY: all test clean

all: $(BUILD)/max2sat

$(BUILD)/max2sat: $(BUILD)/main.o $(LIB_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD)/%.o: src/%.cpp src/*.hpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(BUILD)/teste_%: tests/teste_%.cpp $(LIB_OBJS) src/*.hpp tests/*.hpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -o $@ $< $(LIB_OBJS)

test: $(TESTES)
	@for t in $(TESTES); do ./$$t || exit 1; done

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD)
