MPICXX  ?= mpicxx
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra

SRCS := $(wildcard 1M/*.cpp 2M/*.cpp 3M/*.cpp 4M/*.cpp 5M/*.cpp)
BINS := $(SRCS:.cpp=)

all: $(BINS)

%: %.cpp
	$(MPICXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f $(BINS) 1M/*.exe 2M/*.exe 3M/*.exe 4M/*.exe 5M/*.exe

.PHONY: all clean
