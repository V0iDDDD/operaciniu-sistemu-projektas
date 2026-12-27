#ifndef PROCESS_TYPES_HPP
#define PROCESS_TYPES_HPP

#include "resource.hpp"
#include "../machine.hpp"
#include <cstdint>
#include <string>

class Kernel;
class ProcessList;

enum ProcessState {sRun, sReady, sBlock, sReadyStop, sBlockStop};
enum PIReg {piNone, piInvalidOpCode, piInvalidAddress, piOverflow, piIllegalAssignment};
enum SIReg {siNone, siGetData, siPutData, siHalt};

class SavedRegisters
{
    public:
        Word PTR, A, B;
        uint16_t PC;
        PIReg PI;
        SIReg SI;
        uint8_t SF, MODE, TI;
        SavedRegisters();
};

class Process
{
    protected:
        uint8_t step = 1; // kaip diagramose
    public:
        ProcessList* list;
        uint16_t ID;
        SavedRegisters saved_registers;
        ResourceList* created_resources;
        ElementList* owned_resources;
        ProcessState state;
        uint8_t priority;
        Process* parent;
        ProcessList* children;
        Kernel* kernel;
        std::string username;
        Process(Process* parent, ProcessState state, uint8_t priority, ElementList* elements, std::string username);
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