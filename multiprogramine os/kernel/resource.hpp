#ifndef RESOURCE_HPP
#define RESOURCE_HPP

#include <cstdint>

class Process;
class ProcessList;
class Kernel;
class ElementList;
class ResourceList;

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
        ElementList* element_list;
        Process* receiver;
        Process* sender;
        bool ret_list;
        Element();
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