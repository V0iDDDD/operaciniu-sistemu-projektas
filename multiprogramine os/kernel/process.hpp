#ifndef PROCESS_TYPES_HPP
#define PROCESS_TYPES_HPP

#include "resource.hpp"
#include "../machine.hpp"
#include "../cpu.hpp"
#include <cstdint>
#include <string>
#include <vector>

class Kernel;
class ProcessList;

enum ProcessState {sRun, sReady, sBlock, sReadyStop, sBlockStop};
enum InterruptType {tPI, tSI, tTI};

class Process
{
    protected:
        uint8_t step = 1; // kaip diagramose
    public:
        ProcessList* list;
        uint16_t ID;
        Cpu saved_registers;
        ResourceList* created_resources;
        std::vector<Element*> owned_resources;
        ProcessState state;
        uint8_t priority;
        Process* parent;
        ProcessList* children;
        Kernel* kernel = nullptr;
        std::string username;
        Process(Process* parent, ProcessState state, uint8_t priority, Element* element, std::string username);
        Element* getElement(ResourceType type);
        void stop();
        void start();
        virtual void run() = 0;
        virtual ~Process() {} // kad trinant paveldejusios klases objekta
        // (kazkoki konkretu procesa) butu kvieciamas ne tik ~Process(), bet
        // ir to procesos destruktorius (pvz ~Loader())
};

class ProcessList
{
    public:
        Kernel* kernel;
        Process** processes;
        uint16_t count;
        ProcessList();
        void add(Process* process);
};


#endif