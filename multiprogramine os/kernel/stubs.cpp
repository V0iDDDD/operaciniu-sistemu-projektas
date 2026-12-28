#include "system.hpp"

void ProgramValidator::run()
{
    switch(step)
    {
        case 1:
        kernel->request(rProgramName);
        break;
    }
}

void JobGovernor::run()
{

}

void VirtualMachine::run()
{

}

void ReadFromInterface::run()
{
    switch(step)
    {
        case 1:
        kernel->request(rKeyboardInput);
        break;
    }
}