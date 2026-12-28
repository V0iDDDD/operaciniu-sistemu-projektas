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
//imitacija
void ReadFromInterface::run()
{
    switch(step)
    {
        case 1:
            kernel->release(rOutputLine, nullptr, 0, "Hello from OS");
            break;
        
        case 2:
            break; //atiduoda procesoriu kitiems
        case 3:
            kernel->release(rMosEnd);
            break;
        
        case 4:
            kernel->request(rKeyboardInput);
            break;
    }

    step++;
}