CC ?= cc
CXX ?= c++
RUSTC ?= rustc
JAVAC ?= javac
JAVA ?= java
PYTHON ?= python3

CFLAGS ?= -O2 -Wall -Wextra -Wpedantic -Werror
CXXFLAGS ?= -O2 -Wall -Wextra -Wpedantic -Werror
RUSTFLAGS ?= -D warnings

ASTAR = exemplier/recherche/astar
QLEARNING = exemplier/apprentissage/q-learning
BUILD = build

.PHONY: all check astar q-learning

all: astar q-learning

astar: $(BUILD)/c/astar $(BUILD)/cpp/astar $(BUILD)/rust/astar $(BUILD)/java/AStar.class
q-learning: $(BUILD)/c/q-learning $(BUILD)/cpp/q-learning $(BUILD)/rust/q-learning $(BUILD)/java/QLearning.class

check: all
	JAVA="$(JAVA)" $(PYTHON) tests/check.py

$(BUILD)/c/astar: $(ASTAR)/c/main.c Makefile
	mkdir -p "$(@D)"
	$(CC) -std=c11 $(CFLAGS) "$<" -o "$@"

$(BUILD)/c/q-learning: $(QLEARNING)/c/main.c Makefile
	mkdir -p "$(@D)"
	$(CC) -std=c11 $(CFLAGS) "$<" -o "$@"

$(BUILD)/cpp/astar: $(ASTAR)/cpp/main.cpp Makefile
	mkdir -p "$(@D)"
	$(CXX) -std=c++17 $(CXXFLAGS) "$<" -o "$@"

$(BUILD)/cpp/q-learning: $(QLEARNING)/cpp/main.cpp Makefile
	mkdir -p "$(@D)"
	$(CXX) -std=c++17 $(CXXFLAGS) "$<" -o "$@"

$(BUILD)/rust/astar: $(ASTAR)/rust/main.rs Makefile
	mkdir -p "$(@D)"
	$(RUSTC) --edition 2021 $(RUSTFLAGS) "$<" -o "$@"

$(BUILD)/rust/q-learning: $(QLEARNING)/rust/main.rs Makefile
	mkdir -p "$(@D)"
	$(RUSTC) --edition 2021 $(RUSTFLAGS) "$<" -o "$@"

$(BUILD)/java/AStar.class: $(ASTAR)/java/AStar.java Makefile
	mkdir -p "$(@D)"
	$(JAVAC) --release 21 -encoding UTF-8 -Xlint:all -Werror -d "$(@D)" "$<"

$(BUILD)/java/QLearning.class: $(QLEARNING)/java/QLearning.java Makefile
	mkdir -p "$(@D)"
	$(JAVAC) --release 21 -encoding UTF-8 -Xlint:all -Werror -d "$(@D)" "$<"
