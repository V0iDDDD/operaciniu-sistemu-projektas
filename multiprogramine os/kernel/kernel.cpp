#include <iostream>
#include <vector>
#include <algorithm>
#include "kernel.hpp"
#include "system.hpp"

Kernel::Kernel(RealMachine* rm)
{
    running = nullptr;
    real_machine = rm;

    StartStop* startstop = new StartStop(nullptr, ProcessState::sReady, 2, nullptr, "StartStop");
    createProcess(startstop);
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

void Kernel::createProcess(Process* p) 
{
    p->kernel = this;
    p->ID = next_id++;
    processes.push_back(p);
    if (p->parent != nullptr)
        p->parent->children.push_back(p);
    
    std::cout << "Sukurtas procesas " << p->username << '#' << p->ID << '\n';
}

void Kernel::runProcess()
{
    running->run();
}

void Kernel::destroyProcess(Process* p)
{
    // sunaikinti proceso vaikinius procesus
    std::vector<Process*> children = p->children;
    for (Process* c : children) 
        destroyProcess(c);
    
    // isimti p is processes
    processes.erase(std::remove(processes.begin(), processes.end(), p), processes.end());

    // isimti p is visu resursu waiting sarasu, nes procesas galejo kazko laukti
    for (Resource& r : resources)
        r.waiting.erase(std::remove(r.waiting.begin(), r.waiting.end(), p), r.waiting.end());

    // isimti p is tevo children
    if (p->parent != nullptr)
        p->parent->children.erase(std::remove(p->parent->children.begin(), p->parent->children.end(), p), p->parent->children.end());

    // istrinti proceso owned_resources.
    // statinius resursus JG atlaisvina pats pries NonExistent,
    // cia lieka tik pranesimai
    for (Element* e : p->owned_resources)
        delete e;

    if (running == p) running = nullptr;

    std::cout << "Sunaikintas procesas " << p->username << '#' << p->ID << '\n';

    delete p;
}
