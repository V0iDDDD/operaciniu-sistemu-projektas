#include "system.hpp"

/*
Interrupt klasei (system.hpp) reikia lauku:
int type; // pertraukimo tipas (2 zingsnis)
Process* gov; // JobGovernor, kuriam siunciamas interToGov (3 zingsnis)

reiketu turet
enum InterruptType {tPI, tSI, tTI};

PIReg/SIReg turetu atitikti 2 uzduoties PI/SI reiksmes (cpu.hpp)
*/
void Interrupt::run() {
    Element *intev = getElement(rInterEvent);
    switch (step) {
    case 1:
        kernel->request(rInterEvent);
        step = 2;
        break;
    case 2:
        if  (intev->sender->saved_registers.PI != 0) {
            type = tPI;
        }
        else if (intev->sender->saved_registers.SI != 0) {
            type = tSI;
        }
        else {
            type = tTI;
        }
        step = 3;
        break;
    case 3: 
        gov = intev->sender->parent;
        step = 4;
        break;
    case 4:
        kernel->release(rInterToGov, gov, type);
        step = 1;
        // TODO: consume intev
        break;
    }
    
}