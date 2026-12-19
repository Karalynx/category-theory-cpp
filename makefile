CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra

SRC = $(shell find src/examples -name '*.cpp')
OUT = $(patsubst src/examples%.cpp,out/%,$(SRC))

all: $(OUT)

out/%: src/examples/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf out

.PHONY: all clean