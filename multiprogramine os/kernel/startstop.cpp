#include "system.hpp"
#include <iostream>

void StartStop::run()
{
    switch (step)
    {
        case 1:
            createResources();
            break;
        case 2:
            createProcesses();
            break;
        case 3:
            kernel->request(rMosEnd);
            break;
        case 4:
            deleteProcesses();
            break;
        case 5:
            deleteResources();
            endProgram();
            break;
    }
    step++;
    return;
}

void StartStop::createResources()
{
    // kuriam tik statinius resursus
    // kol kas kiekvienas resursas turi po viena elementa (egzemplioriu)
    for (int i = rUserMemory; i <= rNonExistent; i++)
    {
        Element* e = new Element();
        e->type = (ResourceType)i;
        kernel->resources[i].elements.push_back(e);
    }
    std::cout << "Static resources created\n";
}

void StartStop::createProcesses()
{
    kernel->createProcess(new ReadFromInterface(this, ProcessState::sReady, 2, nullptr, "ReadFromInterface"));
    kernel->createProcess(new ProgramValidator(this, ProcessState::sReady, 2, nullptr, "ProgramValidator"));
    kernel->createProcess(new MainProc(this, ProcessState::sReady, 2, nullptr, "MainProc"));
    kernel->createProcess(new Loader(this, ProcessState::sReady, 2, nullptr, "Loader"));
    kernel->createProcess(new Interrupt(this, ProcessState::sReady, 2, nullptr, "Interrupt"));
    kernel->createProcess(new PrintLine(this, ProcessState::sReady, 2, nullptr, "PrintLine"));
}

void StartStop::deleteProcesses()
{
    std::vector<Process*> kids = children;

    for (Process* p : kids)
    {
        kernel->destroyProcess(p);
    }
}

void StartStop::deleteResources()
{
    for (int i = 0; i < rCount; i++)
    {
        Resource& r = kernel->resources[i];
        for (Element* e : r.elements)
        {
            delete e;
        }
        r.elements.clear();
    }
    std::cout << "Resources destroyed\n";
}

void StartStop::endProgram()
{
    kernel->shutdown = true;
    std::cout << "System shutdown\n";
}