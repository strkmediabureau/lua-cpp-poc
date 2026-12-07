CXX ?= c++
LUA ?= $(firstword $(foreach v,lua5.5 lua5.4 lua,$(shell pkg-config --exists $(v) && echo $(v))))

CXXFLAGS := -std=c++17 -Wall -Wextra $(shell pkg-config --cflags $(LUA) nlohmann_json)
LDFLAGS  := $(shell pkg-config --libs $(LUA)) -lcurl

build/calculator: src/main.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

run: build/calculator
	./build/calculator

clean:
	rm -rf build

.PHONY: run clean