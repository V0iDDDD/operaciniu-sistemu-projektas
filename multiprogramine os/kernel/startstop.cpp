#include "system.hpp"

void StartStop::run()
{
    switch (step)
    {
        case 0:
            createResources();
            break;
        case 1:
            createProcesses();
            break;
        case 2:
            deleteProcesses();
            break;
        case 3:
            deleteResources();
            break;
        case 4:
            endProgram();
            break;
    }
    step++;
    return;
}

void StartStop::createResources()
{
    Resource* user_memory = new Resource(this, 0);
    Resource* supervisor_memory = new Resource(this, 1);
    Resource* channel_device = new Resource(this, 2);
    Resource* semaphore = new Resource(this, 3);
    Resource* nonexistent = new Resource(this, 4);
    // add to resource list?
}

void StartStop::createProcesses()
{
    ReadFromInterface read_from_interface = ReadFromInterface(this, ProcessState::sReady, 2, nullptr, "ReadFromInterface");
    ProgramValidator program_validator = ProgramValidator(this, ProcessState::sReady, 2, nullptr, "ProgramValidator");
    MainProc(this, ProcessState::sReady, 2, nullptr, "MainProc");
    Loader(this, ProcessState::sReady, 2, nullptr, "Loader");
    Interrupt(this, ProcessState::sReady, 2, nullptr, "Interrupt");
    PrintLine(this, ProcessState::sReady, 2, nullptr, "PrintLine");

    // add to process list?

    state = ProcessState::sBlock;
}

void StartStop::deleteProcesses()
{
    ProcessList* list = kernel->processes;
    for (uint16_t i = 0; i < list->count; i++)
    {
        Process* process = list->processes[i];
        if (process != nullptr)
            delete list->processes[i];
    }
}