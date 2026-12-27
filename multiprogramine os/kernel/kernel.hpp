#ifndef KERNEL_HPP
#define KERNEL_HPP

#include "process.hpp"
#include "resource.hpp"
#include "../real_machine.hpp"
#include <cstdint>
#include <string>
#include <vector>

class Kernel
{
    public:
        uint16_t next_id = 1;
        std::vector<Process*> processes;
        Resource resources[rOutputLine + 1];
        Process* running;
        RealMachine* real_machine;
        Kernel(RealMachine* real_machine);
        void processPlanner();
        void runProcess();
        void createProcess(Process* p);
        void destroyProcess(Process* p);
        void request(ResourceType type);
        void release(ResourceType type, Process* receiver = nullptr, int number = 0, std::string text = "");
};

#endif