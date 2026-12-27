#ifndef SYSTEM_HPP
#define SYSTEM_HPP

#include "kernel.hpp"

class StartStop : public Process
{
    private:
        void createResources();
        void createProcesses();
        void deleteResources();
        void deleteProcesses();
        void endProgram();
    public:
        StartStop(Process* parent, ProcessState state, uint8_t priority, ElementList* elements, std::string username);
        void run();
};

class ReadFromInterface : public Process
{
    public:
        ReadFromInterface(Process* parent, ProcessState state, uint8_t priority, ElementList* elements, std::string username);
        void run();
};

class ProgramValidator : public Process
{
    private:
        void checkProgramName();
        void validateProgram();
    public:
        ProgramValidator(Process* parent, ProcessState state, uint8_t priority, ElementList* elements, std::string username);
        void run();
};

class MainProc : public Process
{
    public:
        MainProc(Process* parent, ProcessState state, uint8_t priority, ElementList* elements, std::string username);
        void run();
};

class Loader : public Process
{
    public:
        Loader(Process* parent, ProcessState state, uint8_t priority, ElementList* elements, std::string username);
        void run();
};

class Interrupt : public Process
{
    public:
        Interrupt(Process* parent, ProcessState state, uint8_t priority, ElementList* elements, std::string username);
        void run();
};

class PrintLine : public Process
{
    public:
        PrintLine(Process* parent, ProcessState state, uint8_t priority, ElementList* elements, std::string username);
        void run();
};

#endif // SYSTEM_HPP