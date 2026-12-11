#ifndef REAL_MACHINE_HPP
#define REAL_MACHINE_HPP
#include "memory.hpp"
#include "external_memory.hpp"
#include "channel_device.hpp"
#include "cpu.hpp"
#include "program_loader.hpp"

class RealMachine {
public:
    RealMachine();

    Memory mem;
    ExternalMemory extmem;
    ChannelDevice chadev;
    Cpu cpu;
    uint16_t timerInterrupts = 0;

    std::array<bool, USER_BLOCKS - SHARED_BLOCKS> usedBlocks = {};
    bool isProgramLoaded = false;
    std::string stopReason;
    
    bool loadProgramByName(const std::string &programName, std::string &errorMsg);
    void stepRM();
    bool test();
    void endProgram(std::string stopReasonMsg);
    
private:
    void outputText(const std::string &text);

    // false, jei ivesties nera
    bool inputText(std::string &text);
    int getxyFromCommand();
};

#endif // REAL_MACHINE_HPP