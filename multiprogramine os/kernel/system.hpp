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
        using Process::Process; // visu procesu konstruktorius realiai toks pat kaip Process
        // taip tiesiog galima isvengt rasyt ta pati visur
        void run() override;
};

class ReadFromInterface : public Process
{
    public:
        using Process::Process; 
        void run() override;
};

class ProgramValidator : public Process
{
    private:
        void checkProgramName();
        void validateProgram();
    public:
        using Process::Process;
        void run() override;
};

class MainProc : public Process
{
    public:
        using Process::Process;
        void run() override;
};

class Loader : public Process
{
    public:
        using Process::Process;
        void run() override;
};

class Interrupt : public Process
{
    private:
        int type;
        Process* gov;
    public:
        using Process::Process;
        void run() override;
};

class PrintLine : public Process
{
    public:
        using Process::Process;
        void run() override;
};

class JobGovernor : public Process
{
    public:
        using Process::Process;
        void run() override;
};

class VirtualMachine : public Process
{
    public:
        using Process::Process;
        void run() override;
};

#endif // SYSTEM_HPP