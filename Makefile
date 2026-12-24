CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Isrc -MMD -MP

LIB_OBJS  = src/QuantumState.o
TEST_OBJS = tests/test_state.o $(LIB_OBJS)

ifeq ($(OS),Windows_NT)
    EXE = .exe
    RUN =
    CLEAN_CMD = del /Q /F test_runner.exe src\*.o src\*.d tests\*.o tests\*.d
else
    EXE =
    RUN = ./
    CLEAN_CMD = rm -f test_runner src/*.o src/*.d tests/*.o tests/*.d
endif

TEST_TARGET = test_runner$(EXE)

.PHONY: all test clean

all: $(LIB_OBJS)

test: $(TEST_TARGET)
	$(RUN)$(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	$(CLEAN_CMD)

-include $(TEST_OBJS:.o=.d)