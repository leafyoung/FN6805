all: main

CXX = clang++
override CXXFLAGS += -g -Wmost -Werror --std=c++17

# 55-span and 56-ranges need C++20, so they are left out; see smoke_test.sh.
SRCS = $(shell find . \( -name '.ccls-cache' -o -name '55-span' -o -name '56-ranges' \) -type d -prune -o -type f -name '*.cpp' -print | sed -e 's/ /\\ /g')
HEADERS = $(shell find . -name '.ccls-cache' -type d -prune -o -type f -name '*.h' -print | sed -e 's/ /\\ /g')

main: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o "$@"

main-debug: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -O0 $(SRCS) -o "$@"

clean:
	rm -f main main-debug