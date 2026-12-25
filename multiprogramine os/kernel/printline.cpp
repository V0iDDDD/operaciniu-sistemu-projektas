#include "system.hpp"

PrintLine::PrintLine(Process* parent, ProcessState state, uint8_t priority, ElementList elements, std::string username)
{
    Process(parent, state, priority, elements, username);

    this->state = 
}