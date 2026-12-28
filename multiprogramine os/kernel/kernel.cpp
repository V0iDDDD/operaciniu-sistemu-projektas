#include <iostream>
#include <vector>
#include <algorithm>
#include "kernel.hpp"
#include "system.hpp"

const char* resourceNames[rCount] = {
    "UserMemory", "SupervisorMemory", "ChannelDevice", "Semaphore", "NonExistent", 
    "MosEnd", "KeyboardInput", "ProgramName", "TaskInSupMemory", "LoadPackage", "FromLoader",
    "InterEvent", "InterToGov", "UserInput", "OutputLine"
};

bool Kernel::giveElement(Resource& r, Process* p)
{
    for (Element* e : r.elements) 
    {   
        // nullptr - elementas tinka bet kuriam procesui
        if (e->receiver == nullptr || e->receiver == p) 
        {
            r.elements.erase(std::remove(r.elements.begin(), r.elements.end(), e), r.elements.end());
            p->owned_resources.push_back(e); 
            std::cout << p->username << '#' << p->ID << " received " << resourceNames[e->type] << '\n';
            return true;
        }
    }
    return false;
}

void Kernel::request(ResourceType type)
{
    Resource& r = resources[type];
    if (giveElement(r, running)) 
        return;

    running->state = sBlock;
    r.waiting.push_back(running);
    std::cout << running->username << '#' << running->ID << " is waiting for " << resourceNames[type] << '\n';
    
}
void Kernel::release(ResourceType type, Process* receiver, int number, std::string text)
{
    Resource& r = resources[type];
    Element* e;
    if (type <= rNonExistent) // statinis resursas
    {
        e = running->getElement(type);
        if (e != nullptr)
            running->owned_resources.erase(std::remove(running->owned_resources.begin(), running->owned_resources.end(), e), running->owned_resources.end());
        else 
        {
            std::cout << "Error: process " << running->username << '#' << running->ID << " attempted to release a static resource " << resourceNames[type] << " which it doesn't own" << '\n'; 
            return;
        }   
    }
    else
    {
        e = new Element();
        e->type = type;
        e->receiver = receiver;
        e->number = number;
        e->text = text;
        e->sender = running;
    }

    r.elements.push_back(e);
    std::cout << running->username << '#' << running->ID << " released " << resourceNames[type] << '\n';

    std::vector<Process*> waitproc = r.waiting;

    for (Process* p : waitproc)
    {
        if (giveElement(r, p))
        {
            r.waiting.erase(std::remove(r.waiting.begin(), r.waiting.end(), p), r.waiting.end());
            p->state = sReady;
        }
    }
}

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
    if (running != nullptr && running->state == sRun) 
        running->state = sReady;
    
    Process* best = nullptr;

    for (Process* p : processes) {
        if (p->state == sReady)
        {
            if (best == nullptr || p->priority > best->priority) 
                best = p;
        }
    }

    if (best != nullptr)
    {
        processes.erase(std::remove(processes.begin(), processes.end(), best), processes.end());
        processes.push_back(best); // perkeliam i gala, kad kitakart pirmesnis butu kitas
        best->state = sRun;
        running = best;
    }
    else
    {
        running = nullptr; // kai bus Idle, sio atvejo nebus, nes Idle visada pasiruoses
    }
}

void Kernel::createProcess(Process* p) 
{
    p->kernel = this;
    p->ID = next_id++;
    processes.push_back(p);
    if (p->parent != nullptr)
        p->parent->children.push_back(p);
    
    std::cout << "Process created: " << p->username << '#' << p->ID << '\n';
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

    std::cout << "Process destroyed: " << p->username << '#' << p->ID << '\n';

    delete p;
}

Kernel::~Kernel()
{
    std::vector<Process*> copy = processes;

    for (Process* p : copy)
    {
        if (p->parent == nullptr)
            destroyProcess(p);
    }

    for (int i = 0; i < rCount; i++)
    {
        Resource& r = resources[i];
        for (Element* e : r.elements)
        {
            delete e;
        }
        r.elements.clear();
    }
}
