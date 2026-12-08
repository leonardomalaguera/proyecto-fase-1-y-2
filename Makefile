CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -I. -MMD -MP

ifeq ($(OS),Windows_NT)
    EXE := .exe
endif
TARGET := proyecto$(EXE)

# todos los .cpp de la raiz y de las carpetas de modulos
SRCS := $(wildcard *.cpp) $(wildcard */*.cpp)
OBJS := $(SRCS:.cpp=.o)
DEPS := $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

.PHONY: all clean

-include $(DEPS)