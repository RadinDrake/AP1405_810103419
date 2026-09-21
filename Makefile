CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2

SRCS := main.cpp Bin.cpp Warehouse.cpp Shipment.cpp
OBJS := $(SRCS:.cpp=.o)
TARGET := AnbarDar

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)