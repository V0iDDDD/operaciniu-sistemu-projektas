#include "system.hpp"
/*
cia sitos funkcijos jauciu kernel turetu but
prasyt taip: void request(ResourceType type);
atlaisvint kazkaip taip: void release(ResourceType type, Process* receiver = nullptr, int number = 0, std::string text = "");
siuntejas visada running, todel nereikia jo perduot i guess

ir tokio enum i resource.hpp reiketu:
enum ResourceType {
    rUserMemory, rSupervisorMemory, rChannelDevice, rSemaphore, rNonExistent, 
    rMosEnd, rKeyboardInput, rProgramName, rTaskInSupMemory, rLoadPackage, rFromLoader,
    rInterEvent, rInterToGov, rUserInput, rOutputLine
};

Element *getElement(ResourceType type) yra Process metodas,
grazina pirma proceso gauta (owned_resources) nurodyto tipo elementa
arba nullptr, jei tokio nera.

Element reiketu papildomu lauku:
ResourceType type; 
int number; 
string text;

Reikia funkcijos, kuri isima elementa is owned_resources ir istrina
(pvz kernel->consume(pkg) arba Process metodas idk)

run() turi buti virtual, o step prasideti nuo 1 
(tada diagramas atitiks)

Konstruktoriai visiems procesams turbut panasus bus tai gal
kazkaip galima Process konstruktoriui visus perduot?
Arba kiekvienam atskirai su : Process(...), 
arba system.hpp klasese using Process::Process; (tada atskiru nereikia) 
*/
void Loader::run() {
    Element *pkg = getElement(rLoadPackage);
    switch (step) {
    case 1:
        kernel->request(rLoadPackage);
        step = 2;
        break;
    case 2:
        kernel->request(rChannelDevice);
        step = 3;
        break;
    case 3: 
    {
        kernel->real_machine->chadev.ST = ST_DT_SUPERVISOR_MEMORY;
        kernel->real_machine->chadev.DT = ST_DT_USER_MEMORY;

        int ptr = pkg->number; 
        // LoadPackage resurso number = puslapiu lenteles blokas
        for (int i = 0; i < VIRTUAL_BLOCKS; ++i) {
            kernel->real_machine->chadev.SB = i;
            Word w = kernel->real_machine->mem.readWord(ptr * BLOCK_WORDS + i);
            uint16_t num;
            fromHex(w, num);
            kernel->real_machine->chadev.DB = num;
            kernel->real_machine->chadev.xchg();
        }
        step = 4;
        break;
    }
    case 4:
        kernel->release(rChannelDevice); // statinis resursas
        step = 5;
        break;
    case 5:
        kernel->release(rFromLoader, pkg->sender); // pranesimas konkreciam JobGovernor
        step = 1;
        // TODO: consume pkg
        break;
    }
    
}