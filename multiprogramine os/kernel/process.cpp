#include "process.hpp"

Process::Process(Process* parent, ProcessState state, uint8_t priority, ElementList* elements, std::string username)
{
    this->parent = parent;
    this->state = state;
    this->priority = priority;
    this->owned_resources = elements;
    this->username = username;
}

void Process::stop()
{
    switch (state)
    {
        case ProcessState::sBlock:
            state = ProcessState::sBlockStop;
            break;
        case ProcessState::sRun:
        case ProcessState::sReady:
            state = ProcessState::sReadyStop;
            break;
        default:
            return;
    }
}

void Process::start()
{
    switch (state)
    {
        case ProcessState::sBlockStop:
            state = ProcessState::sBlock;
            break;
        case ProcessState::sReadyStop:
            state = ProcessState::sReady;
            break;
        default:
            return;
    }
}