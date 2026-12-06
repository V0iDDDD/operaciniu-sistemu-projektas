#include "real_machine.hpp"
#include "virtual_machine.hpp"

RealMachine::RealMachine() : chadev(mem, extmem) {}

bool RealMachine::loadProgramByName(const std::string &programName, std::string &errorMsg) {
    stopReason = "";
    if(!loadProgramFromDiskByName(mem, chadev, extmem, usedBlocks, programName, cpu.PTR, errorMsg)) {
        return false;
    }

    cpu.PC = 0;
    cpu.A = "0000";
    cpu.B = "0000";
    cpu.SF = 0;
    cpu.PI = 0;
    cpu.SI = 0;
    cpu.TI = TI_START;
    cpu.MODE = MODE_USER;

    isProgramRunning = true;

    return true;
}

void RealMachine::stepRM() {
    if (!isProgramRunning) {
        return;
    }

    stepVM(mem, cpu);
    uint8_t ticks = (cpu.SI >= SI_GI && cpu.SI <= SI_WS) ? TICKS_SI : TICKS_DEFAULT;

    if (ticks < cpu.TI) {
        cpu.TI -= ticks;
    } 
    else {
        cpu.TI = 0;
    }
    
    if (test()) {
        cpu.MODE = MODE_SUPER;
        if (cpu.PI != 0) {
            if (cpu.PI == PI_ADDRESS) endProgram("Program terminated: PI = 1 (invalid address)");
            if (cpu.PI == PI_OPCODE) endProgram("Program terminated: PI = 2 (unknown command)");
            if (cpu.PI == PI_DIVISION) endProgram("Program terminated: PI = 3 (division error)");
            if (cpu.PI == PI_ASSIGNMENT) endProgram("Program terminated: PI = 4 (invalid assignment)");
        }

        if (cpu.SI == SI_HALT) endProgram("Program finished (HALT)");

        else if (cpu.SI != 0) {
            // TODO: apdoroti SI 1-8, 10-11
            cpu.SI = 0;
        }

        if (cpu.TI == 0) cpu.TI = TI_START;

        cpu.MODE = MODE_USER;
    }
}

bool RealMachine::test() {
    if (cpu.PI != 0 || cpu.SI != 0 || cpu.TI == 0) {
        return true;
    }
    else {
        return false;
    }
}

void RealMachine::endProgram(std::string stopReasonMsg) {
    stopReason = stopReasonMsg;
    isProgramRunning = false;

    uint16_t tableBlock; // a2 * 16 + a3, kur ptr = a0a1a2a3
    uint16_t blockUsedByVM;
    fromHex(cpu.PTR, tableBlock);

    usedBlocks.at(tableBlock) = false;

    for (int i = 0; i < VIRTUAL_BLOCKS; ++i) {
        fromHex(mem.readWord(tableBlock * BLOCK_WORDS + i), blockUsedByVM);
        usedBlocks.at(blockUsedByVM) = false;
    }
}

