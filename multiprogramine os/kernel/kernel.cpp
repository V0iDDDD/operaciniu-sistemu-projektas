#include "kernel.hpp"
#include "system.hpp"

Kernel::Kernel(RealMachine* rm)
{
    running = nullptr;
    real_machine = rm;

    StartStop* startstop = new StartStop(nullptr, ProcessState::sReady, 2, nullptr, "StartStop");
    running = startstop;
}

void Kernel::processPlanner()
{
    /*
    if (running->state == ProcessState::sBlock)
    {
        // add to blocked list
    }

    Process* highest = ready_procs->processes[0];

    // get first ready process with highest priority
    for (uint16_t i = 0; i < ready_procs->count; i++)
        if (ready_procs->processes[i]->priority > highest->priority)
            highest = ready_procs->processes[i];
    
    running = highest;
    */
}

void Kernel::runProcess()
{
    running->run();
}