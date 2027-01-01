# Convenience wrapper around CMake (the original makeFile was empty and misnamed).
BUILD ?= build
CMAKE ?= cmake

.PHONY: all build test run clean core

all: build

build:
	$(CMAKE) -S . -B $(BUILD) -DCMAKE_BUILD_TYPE=Release
	$(CMAKE) --build $(BUILD) -j

# Logic and tests only: no SFML needed.
core:
	$(CMAKE) -S . -B $(BUILD)-core -DARCADE_BUILD_UI=OFF
	$(CMAKE) --build $(BUILD)-core -j
	ctest --test-dir $(BUILD)-core --output-on-failure

test: build
	ctest --test-dir $(BUILD) --output-on-failure

run: build
	./$(BUILD)/arcade

clean:
	rm -rf $(BUILD) $(BUILD)-core
