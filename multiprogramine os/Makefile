CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
SRCS := main.cpp alu.cpp memory.cpp paging.cpp channel_device.cpp external_memory.cpp program_loader.cpp virtual_machine.cpp real_machine.cpp $(wildcard kernel/*.cpp)
HDRS := $(wildcard *.hpp) $(wildcard kernel/*.hpp)

vmrm: $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) -o $@ $(SRCS)

run: vmrm
	./vmrm

clean:
	rm -f vmrm

.PHONY: run clean
