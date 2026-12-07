#include <iostream>
#include <string>
#include "real_machine.hpp"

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
            }
        }
        else if (command == "run") {
            if (argument != "") {
                if (!rm.loadProgramByName(argument, errorMsg)) {
                    std::cout << errorMsg << '\n';
                    continue;
                }
                else {
                    std::cout << "Program loaded successfully" << '\n';
                }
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
            
        else if (command == "q") {
            break;
        }
        else {
            std::cout <<"Unknown command" << '\n';
        }
    }
    return 0;
}