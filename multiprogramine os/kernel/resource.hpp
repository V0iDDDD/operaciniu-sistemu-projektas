#ifndef RESOURCE_HPP
#define RESOURCE_HPP

#include <cstdint>
#include <string>

class Process;
class ProcessList;
class Kernel;
class ElementList;
class ResourceList;

enum ResourceType {
    rUserMemory, rSupervisorMemory, rChannelDevice, rSemaphore, rNonExistent, 
    rMosEnd, rKeyboardInput, rProgramName, rTaskInSupMemory, rLoadPackage, rFromLoader,
    rInterEvent, rInterToGov, rUserInput, rOutputLine
};

class Resource
{
    public:
        uint16_t ID;
        Process* creator;
        ElementList* list;
        ProcessList* waiting_procs;
        uint16_t waiting_count;
        Kernel* kernel;
        ResourceList* resource_list;
        // TList FWaitingProcPoint;
        Resource(Process* creator, uint16_t id);
};

class ResourceList
{
    public:
        Kernel* kernel;
        Resource* resources;
        uint16_t count;
        ResourceList();
};

class Element
{
    public:
        ResourceType type; 
        int number = 0; 
        std::string text;
        ElementList* element_list = nullptr;
        Process* receiver = nullptr;
        Process* sender = nullptr;
        bool ret_list = false;
};

class ElementList
{
    public:
        Resource* resource;
        Element* elements;
        uint16_t count;
        ElementList();
};

#endif