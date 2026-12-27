#include "process.hpp"

Process::Process(Process* parent, ProcessState state, uint8_t priority, Element* element, std::string username)
{
    this->parent = parent;
    this->state = state;
    this->priority = priority;
    if (element != nullptr) 
        this->owned_resources.push_back(element);
    this->username = username;
}

Element* Process::getElement(ResourceType type)
{
    for (Element* e : owned_resources) {
        if (e->type == type) {
            return e;
        }
    }
    
    return nullptr;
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