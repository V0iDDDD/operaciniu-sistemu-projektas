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

void showBlock(RealMachine &rm, int blockNum, int markedWord) {
    std::string padding = (blockNum < 10) ? "0" : "";
    std::cout << padding << blockNum << ": ";
    for (int i = 0; i < BLOCK_WORDS; ++i) {
        std::cout << (i == markedWord ? '[' : ' ');
        std::cout << formatWord(rm.mem.readWord(blockNum * BLOCK_WORDS + i));
        std::cout << (i == markedWord ? ']' : ' ');
    }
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

    showBlock(rm, realBlock, offset);
    std::cout << '\n';
}

void showExternalDeviceState(RealMachine &rm) {
    std::cout << "Channel device: SB=" << rm.chadev.SB << "  DB=" << rm.chadev.DB;
    std::cout << "  ST=" << (int)rm.chadev.ST << "  DT=" << (int)rm.chadev.DT << '\n';
    std::cout << "Disk: " << rm.extmem.getFileName() << " (" << rm.extmem.numberOfBlocks() << " blocks)" << '\n';
 }

void showPanel(RealMachine &rm) {
    std::cout << std::string(110, '-') << '\n';
    showExternalDeviceState(rm);
    std::cout << '\n';
    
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

    std::cout << std::string(110, '-') << '\n';
}

int main(int argc, char *argv[]) {
    RealMachine rm;
    std::string errorMsg, fileName;
    if (argc == 2) {
        fileName = argv[1];
    }
    else if (argc > 2) {
        std::cout << "Usage: " << argv[0] <<  " [<external memory file name>] (default: hdd.txt)" << '\n';
        return 1;
    }
    else {
        fileName = "hdd.txt";
    }
    if (!rm.extmem.load(fileName, errorMsg)) {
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

        else if (line == "") {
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

        else if (line == "rm") {
            for (int i = 0; i < TOTAL_BLOCKS; ++i) {
                showBlock(rm, i, -1);
                std::cout << '\n';
            }
        }

        else if (command == "rm" && argument != "") {
            int n = 0;
            char c;
            bool validBlock = true;
            for (size_t i = 0; i < argument.length(); ++i) {
                c = argument[i];
                if (c < '0' || c > '9') {
                    std::cout << "Invalid block number" << '\n';
                    validBlock = false;
                    break;
                }
                else if (n >= TOTAL_BLOCKS){
                    std::cout << "Invalid block number" << '\n';
                    validBlock = false;
                    break;
                }
                else {    
                    n = n * 10 + (c - '0');
                }
            }

            if (n >= TOTAL_BLOCKS && validBlock){
                std::cout << "Invalid block number" << '\n';
                validBlock = false;
            }

            else if (validBlock) {
                showBlock(rm, n, -1);
                std::cout << '\n';
            }
        }

        else if (line == "vm") {
            if (!rm.isProgramLoaded) {
                std::cout << "No program to run" << '\n';
            }
            else {
                int realAddressOfNextCommand = translate(rm.mem, rm.cpu.PTR, rm.cpu.PC);
                if (realAddressOfNextCommand == -1) {
                    std::cout << "Invalid address" << '\n';
                }

                int realBlockOfNextCommand = realAddressOfNextCommand / BLOCK_WORDS;
                int offset = realAddressOfNextCommand % BLOCK_WORDS;
                int realAddressWord, realBlockWord, markedWord;
                for (int i = 0; i < VIRTUAL_BLOCKS; ++i) {
                    realAddressWord = translate(rm.mem, rm.cpu.PTR, i * BLOCK_WORDS);
                    realBlockWord = realAddressWord / BLOCK_WORDS;
                    std::cout << toHex(i).substr(WORD_SIZE - 1) << " -> ";
                    
                    markedWord = (realBlockWord == realBlockOfNextCommand && realAddressOfNextCommand != -1) ? offset : -1;

                    showBlock(rm, realBlockWord, markedWord);
                    std::cout << '\n';
                }
            }
            
        }

        else {
            std::cout <<"Unknown command" << '\n';
        }
    }
    return 0;
}