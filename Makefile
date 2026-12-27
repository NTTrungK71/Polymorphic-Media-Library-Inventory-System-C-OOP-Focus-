CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
CPPFLAGS += -Iinclude

BUILD    := build
LIB_SRCS := $(filter-out src/main.cpp,$(wildcard src/*.cpp))
LIB_OBJS := $(LIB_SRCS:src/%.cpp=$(BUILD)/%.o)
APP      := $(BUILD)/media_library
TEST     := $(BUILD)/run_tests

.PHONY: all run test sanitize valgrind clean

all: $(APP)

$(APP): $(LIB_OBJS) $(BUILD)/main.o
	$(CXX) $(CXXFLAGS) $^ -o $@

$(TEST): $(LIB_OBJS) $(BUILD)/test_main.o
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD)/%.o: src/%.cpp | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD)/test_main.o: tests/test_main.cpp | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

run: $(APP)
	./$(APP)

test: $(TEST)
	./$(TEST)

# Biên dịch lại với AddressSanitizer + UBSan rồi chạy test
sanitize: clean
	$(MAKE) test CXXFLAGS="-std=c++17 -Wall -Wextra -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer"

valgrind: $(TEST)
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST)

clean:
	rm -rf $(BUILD)

-include $(wildcard $(BUILD)/*.d)
