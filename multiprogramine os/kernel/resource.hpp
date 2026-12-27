#ifndef RESOURCE_HPP
#define RESOURCE_HPP

#include <cstdint>
#include <string>
#include <vector>

class Process;

enum ResourceType {
    rUserMemory, rSupervisorMemory, rChannelDevice, rSemaphore, rNonExistent, 
    rMosEnd, rKeyboardInput, rProgramName, rTaskInSupMemory, rLoadPackage, rFromLoader,
    rInterEvent, rInterToGov, rUserInput, rOutputLine, rCount
};

class Element
{
    public:
        ResourceType type; 
        int number = 0; 
        std::string text;
        Process* receiver = nullptr;
        Process* sender = nullptr;
};

class Resource
{
    public:
       std::vector<Element*> elements; // laisvi elementai (pranesimai arba grazinti statiniai resursai)
       std::vector<Process*> waiting; // procesai, kurie laukia sio resurso
};

#endif