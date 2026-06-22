COMPILER=g++
OPTIONS=-Wall -Werror -std=c++17 -Wunreachable-code -Wconversion -Wshadow -Wextra -fopenmp
COMPILE=$(COMPILER) $(OPTIONS)

BUILD_TARGET=out
CPP_TARGET=program

HEADERS := $(wildcard *.hpp)
SRCS := $(wildcard *.cpp)
OBJS := $(patsubst %.cpp,$(BUILD_TARGET)/%.o,$(SRCS))

all: $(CPP_TARGET)

$(CPP_TARGET): $(OBJS)
	$(COMPILE) $^ -o $(BUILD_TARGET)/$@

$(BUILD_TARGET)/%.o: %.cpp | $(BUILD_TARGET)
	$(COMPILE) -c $< -o $@

$(BUILD_TARGET):
	mkdir -p $@

clean:
	rm -rf $(BUILD_TARGET) $(CPP_TARGET)

.PHONY: all clean