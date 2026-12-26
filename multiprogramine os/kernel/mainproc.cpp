#include "system.hpp"

/*
system.hpp truksta JobGovernor klases.

JobGovernor konstruktoriui reikia perduoti viena Element (pradini resursa),
o dabar jis priima ElementList.

kernel butu patogu turet funkcijas
createProcess/destroyProcess.
Jas naudotu StartStop, MainProc ir JobGovernor 

TaskInSupMemory resurso text = programos pavadinimas 
(ProgramValidator ideda, JobGovernor naudoja pranesimuose).
Tada yra prasme perduot si resursa JobGovernor'iui
*/
void MainProc::run() {
    Element *taskinsupm = getElement(rTaskInSupMemory);
    switch (step) {
    case 1:
        kernel->request(rTaskInSupMemory);
        step = 2;
        break;
    case 2:
        if (taskinsupm->number == 0) {
            step = 4;
        }
        else {
            step = 3;
        }
        break;
    case 3: 
        kernel->createProcess(new JobGovernor(this, sReady, 2, taskinsupm, "JobGovernor"));
        step = 1;
        // TODO: perduoti taskinsupm JobGovernor (išimti iš owned_resources)
        break;
    case 4:
        kernel->destroyProcess(taskinsupm->sender);
        step = 1;
        // TODO: consume TaskInSupMemory
        break;
    }
    
}