#include "real_machine.hpp"
#include "virtual_machine.hpp"
#include "paging.hpp"
#include "alu.hpp"

RealMachine::RealMachine() : chadev(mem, extmem) {}

static bool parseNumber(const std::string &text, int &value) {
    value = 0;
    bool isNegative = false;
    size_t textLen = text.length();
    if (textLen == 0) {
        return false;
    }

    if (text[0] == '-') {
        isNegative = true;
        if (textLen == 1) {
            return false;
        }
    }

    size_t i = isNegative ? 1 : 0;
    for (; i < textLen; ++i) {
        char c = text[i];

        if (c < '0' || c > '9') {
            return false;
        }

        if (value > 32768) { 
            return false;
        }

        value = value * 10 + (c - '0');
    }

    if (isNegative) {
        value = -value;
    }

    if (value < -32768 || value > 32767) {
        return false;
    }

    return true;

}
bool RealMachine::loadProgramByName(const std::string &programName, std::string &errorMsg) {
    Word newPtr;
    if(!loadProgramFromDiskByName(mem, chadev, extmem, usedBlocks, programName, newPtr, errorMsg)) {
        return false;
    }

    if (isProgramLoaded) {
        endProgram("Previously terminated: new program loaded");
    }

    cpu.PTR = newPtr;

    stopReason = "";
    timerInterrupts = 0;

    cpu.PC = 0;
    cpu.A = "0000";
    cpu.B = "0000";
    cpu.SF = 0;
    cpu.PI = 0;
    cpu.SI = 0;
    cpu.TI = TI_START;
    cpu.MODE = MODE_USER;

    isProgramLoaded = true;

    return true;
}

void RealMachine::stepRM() {
    if (!isProgramLoaded) {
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

        if (cpu.SI == SI_HALT) endProgram("Program finished (HALT)");

        else if (cpu.SI != 0) {
            // TODO: apdoroti SI 1-8, 10-11
            if (cpu.SI == SI_PW) {
                int realAddress = translate(mem, cpu.PTR, getxyFromCommand());
                outputText((mem.readWord(realAddress)) + "\n");
            }

            else if (cpu.SI == SI_PI) {
                int realAddress = translate(mem, cpu.PTR, getxyFromCommand());
                Word word = mem.readWord(realAddress);
                uint16_t number;

                if (!fromHex(word, number)) {
                    cpu.PI = PI_ASSIGNMENT;
                }
                else {
                    outputText(std::to_string(toSigned(number)) + "\n");
                }
            }

            else if (cpu.SI == SI_PM) {
                int xy = getxyFromCommand();
                int realAddress;
                std::string text;
                size_t pos;

                for (int i = xy; i < VIRTUAL_BLOCKS * BLOCK_WORDS; ++i) {
                    realAddress = translate(mem, cpu.PTR, i);
                    text += mem.readWord(realAddress);
                    if ((pos = text.find("nnnn")) != std::string::npos) {
                        text = text.substr(0, pos);
                        break;
                    }
                }

                outputText(text + "\n");
            }

            else if (cpu.SI == SI_GW || cpu.SI == SI_GI || cpu.SI == SI_GM) {
                int xy = getxyFromCommand();
                std::string text;
                if(!inputText(text)) endProgram("Program terminated: no input");

                else {
                    if (cpu.SI == SI_GW) {
                        Word word;
                        word = text.substr(0, WORD_SIZE);
                    
                    
                        while(word.length() < WORD_SIZE) {
                            word += " ";
                        }

                        mem.writeWord(translate(mem, cpu.PTR, xy), word);
                    }   

                    else if (cpu.SI == SI_GI) {
                        int value;
                        while (!parseNumber(text, value)) {
                            outputText("Invalid number, try again\n");
                            if (!inputText(text)) {
                                endProgram("Program terminated: no input");
                                break;
                            }
                        }

                        if (isProgramLoaded) {
                            mem.writeWord(translate(mem, cpu.PTR, xy), toHex((uint16_t(value))));
                        }
                    }

                    else if (cpu.SI == SI_GM) {
                        text = text.substr(0, BLOCK_WORDS * WORD_SIZE - WORD_SIZE);
                        text += "nnnn";
                        while (text.length() % WORD_SIZE != 0) {
                            text += " ";
                        }
                        
                        for (size_t i = 0; i < text.length() / WORD_SIZE; ++i) {
                            int realAddress = translate(mem, cpu.PTR, xy + i);
                            if (realAddress == -1) {
                                cpu.PI = PI_ADDRESS;
                                break;
                            }

                            mem.writeWord(realAddress, text.substr(i * WORD_SIZE, WORD_SIZE));
                        }
                    }
                }   
            }
            else if (cpu.SI == SI_LOCK) {
                if (mem.readWord(SEMAPHORE_ADDRESS) == "0001") {
                    cpu.PI = PI_ASSIGNMENT;
                }
                else {
                    mem.writeWord(SEMAPHORE_ADDRESS, "0001");
                }
            }
            else if (cpu.SI == SI_ULCK) {
                if (mem.readWord(SEMAPHORE_ADDRESS) != "0001") {
                    cpu.PI = PI_ASSIGNMENT;
                }
                else {
                    mem.writeWord(SEMAPHORE_ADDRESS, "0000");
                }
            }
            else if (cpu.SI == SI_RS) {
                if (mem.readWord(SEMAPHORE_ADDRESS) != "0001") {
                    cpu.PI = PI_ASSIGNMENT;
                }
                else {
                    int xy = getxyFromCommand();
                    cpu.A = mem.readWord(SHARED_FIRST_BLOCK * BLOCK_WORDS + xy);
                }
            }
            else if (cpu.SI == SI_WS) {
                if (mem.readWord(SEMAPHORE_ADDRESS) != "0001") {
                    cpu.PI = PI_ASSIGNMENT;
                }
                else {
                    int xy = getxyFromCommand();
                    mem.writeWord(SHARED_FIRST_BLOCK * BLOCK_WORDS + xy, cpu.A);
                }
            }
            cpu.SI = 0;
        }

        if (cpu.PI != 0) {
            if (cpu.PI == PI_ADDRESS) endProgram("Program terminated: PI = 1 (invalid address)");
            if (cpu.PI == PI_OPCODE) endProgram("Program terminated: PI = 2 (unknown command)");
            if (cpu.PI == PI_DIVISION) endProgram("Program terminated: PI = 3 (division error)");
            if (cpu.PI == PI_ASSIGNMENT) endProgram("Program terminated: PI = 4 (invalid assignment)");
        }

        if (cpu.TI == 0) {
            cpu.TI = TI_START;
            ++timerInterrupts;
            if (timerInterrupts == MAX_TIMER_INTERRUPTS) {
                endProgram("Program terminated: time limit exceeded");
            }
        }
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
    isProgramLoaded = false;
    mem.writeWord(SEMAPHORE_ADDRESS, "0000");

    uint16_t tableBlock; // a2 * 16 + a3, kur ptr = a0a1a2a3
    uint16_t blockUsedByVM;
    fromHex(cpu.PTR, tableBlock);

    usedBlocks.at(tableBlock) = false;

    for (int i = 0; i < VIRTUAL_BLOCKS; ++i) {
        fromHex(mem.readWord(tableBlock * BLOCK_WORDS + i), blockUsedByVM);
        usedBlocks.at(blockUsedByVM) = false;
    }
}

void RealMachine::outputText(const std::string &text) {
    size_t textLen = text.length();
    std::string paddedText = text;
    Block block;

    while (paddedText.length() % (BLOCK_WORDS * WORD_SIZE) != 0) {
        paddedText.push_back('\0');
    }

    for (size_t i = 0; i < textLen; i += BLOCK_WORDS * WORD_SIZE) {
        for (int j = 0; j < BLOCK_WORDS; ++j) {
            block.at(j) = paddedText.substr(i + j * WORD_SIZE, WORD_SIZE);
        }

        mem.writeBlock(SUPER_FIRST_BLOCK, block);

        chadev.ST = ST_DT_SUPERVISOR_MEMORY;
        chadev.DT = ST_DT_IO_STREAM;
        chadev.SB = 0;
        chadev.xchg();

    }
}

bool RealMachine::inputText(std::string &text) {
    chadev.ST = ST_DT_IO_STREAM;
    chadev.DT = ST_DT_SUPERVISOR_MEMORY;
    chadev.DB = 0;

    if (!chadev.xchg()) return false;

    text = blockToString(mem.readBlock(SUPER_FIRST_BLOCK));

    return true;
}

int RealMachine::getxyFromCommand() {
    int realAddress = translate(mem, cpu.PTR, cpu.PC - 1); // PC - 1, nes padidinam pries vykdyma.
    // translate negali grazinti -1, nes stepVM si adresa ka tik isverte.

    Word command = mem.readWord(realAddress);

    uint16_t xy;
    fromHex("00" + command.substr(2, 2), xy); // jau pravaliduota, nereikia tikrinti ar valid hex.

    return xy;
}
