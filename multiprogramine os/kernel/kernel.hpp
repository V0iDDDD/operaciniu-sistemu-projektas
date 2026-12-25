#ifndef KERNEL_HPP
#define KERNEL_HPP

#include "process.hpp"
#include "resource.hpp"
#include "../real_machine.hpp"
#include <cstdint>
#include <string>

class Kernel
{
    public:
        ProcessList* processes;
        ResourceList* resources;
        ProcessList* ready_procs;
        Process* running;
        RealMachine* real_machine;
        Kernel(RealMachine* real_machine);
        void processPlanner();
        void resourceAllocator();
        void runProcess();
};

#endif