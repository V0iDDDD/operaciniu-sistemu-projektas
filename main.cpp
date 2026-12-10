#include <iostream>
#include <string>
#include "real_machine.hpp"
#include "paging.hpp"

void showRegisters(RealMachine &rm) {
    Cpu &cpu = rm.cpu;

    std::cout << "PTR=" << cpu.PTR << "  A=" << cpu.A << "  B=" << cpu.B << "  PC=" << toHex(cpu.PC) << '\n';
    std::cout << "SF=" << toHex(cpu.SF) << " (CF=" << ((cpu.SF & FLAG_CF) != 0);
    std::cout << " ZF=" << ((cpu.SF & FLAG_ZF) != 0) << " SF=" << ((cpu.SF & FLAG_SF) != 0) << " OF=" << ((cpu.SF & FLAG_OF) != 0) << ")";
    std::cout << "  MODE=" << (int)cpu.MODE << "  PI=" << (int)cpu.PI << "  SI=" << (int)cpu.SI << "  TI=" << (int)cpu.TI << '\n';
}

Word formatWord(const Word &word) {
    std::string formatted = word;
    for (int i = 0; i < WORD_SIZE; ++i) {
        if (word[i] == '\0') formatted[i] = '.';
        if (word[i] == ' ') formatted[i] = '_';
    }

    return formatted;
}

void showNextCommand(RealMachine &rm) {
    Cpu &cpu = rm.cpu;

    int realAddressOfNextCommand = translate(rm.mem, cpu.PTR, cpu.PC);
    if (realAddressOfNextCommand == -1) {
        std::cout << "Invalid address" << '\n';
        return;
    }

    int realBlock = realAddressOfNextCommand / BLOCK_WORDS;
    int offset = realAddressOfNextCommand % BLOCK_WORDS;

    std::cout << "Next: " << rm.mem.readWord(realAddressOfNextCommand);
    std::cout << "  virtual " << toHex(cpu.PC).substr(2, 4) << " -> " << "real " << realAddressOfNextCommand << " (block " << realBlock << ")" << '\n'; 
    std::cout << realBlock << ": ";

    for (int i = 0; i < BLOCK_WORDS; ++i) {
        std::cout << ' ';
        if (i == offset) {
            std::cout << "[";
        }
        std::cout << formatWord(rm.mem.readWord(realBlock * BLOCK_WORDS + i));
        if (i == offset) {
            std::cout << "]";
        }
    }
    std::cout << '\n';
}

void showPanel(RealMachine &rm) {
    std::cout << std::string(86, '-') << '\n';

    showRegisters(rm);
    std::cout << '\n';

    if (rm.isProgramLoaded) {
        showNextCommand(rm);

        std::cout << "\nPress enter to execute one step, run to execute everything" << '\n';
    }
    else {
        if (rm.stopReason != "") {
            std::cout << rm.stopReason << '\n';
        } 
        else {
            std::cout << "No program to run" << '\n';
        }
    }

    std::cout << std::string(86, '-') << '\n';
}

int main() {
    RealMachine rm;
    std::string errorMsg;
    if (!rm.extmem.load("hdd.txt", errorMsg)) {
        std::cout << errorMsg << '\n';
        return 1;
    }

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;

        std::string command, argument;
        size_t space = line.find(' ');

        if (space == std::string::npos) {
            command = line;
        }
        else {
            command = line.substr(0, space);
            argument = line.substr(space + 1);
        }

        if (command == "load") {
            if (!rm.loadProgramByName(argument, errorMsg)) {
                std::cout << errorMsg << '\n';
            }
            else {
                std::cout << "Program loaded successfully" << '\n';
                showPanel(rm);
            }
        }
        else if (command == "run") {
            if (argument != "") {
                std::cout << "run takes no arguments" << '\n';
                continue;
            }
            if (!rm.isProgramLoaded) {
                std::cout << "No program to run" << '\n';
            } 
            else {
                while (rm.isProgramLoaded) {
                    rm.stepRM();
                }
                std::cout << rm.stopReason << '\n';
            }
            
        }
            
        else if (line == "q") {
            break;
        }

        else if (line == "state") {
            showPanel(rm);
        }

        else if (command == "") {
            if (!rm.isProgramLoaded) {
                std::cout << "No program to run" << '\n';
            }
            else {
                int realAddress = translate(rm.mem, rm.cpu.PTR, rm.cpu.PC);
                if (realAddress == -1) {
                    std::cout << "Invalid address" << '\n';
                }
                else {
                    std::cout << "[Executing " << rm.mem.readWord(realAddress) << "]\n";
                }
                rm.stepRM();
                showPanel(rm);
            }
        }

        else {
            std::cout <<"Unknown command" << '\n';
        }
    }
    return 0;
}