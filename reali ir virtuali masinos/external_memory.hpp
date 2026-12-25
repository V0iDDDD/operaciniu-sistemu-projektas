#ifndef EXTERNAL_MEMORY_HPP
#define EXTERNAL_MEMORY_HPP
#include <string>
#include <vector>
#include "machine.hpp"

class ExternalMemory {
    public:
        // perskaito viena isorines atminties eilute (is vektoriaus lines) ir ja grazina.
        // (eilute == blokas, t. y., reikalaujama, kad eilutes ilgis butu <= BLOCK_WORDS * WORD_SIZE).
        Block readBlock(int blockNum);

        // randa, kurioj eilutej prasideda programa, ir grazina tos eilutes (bloko) numeri.
        // grazina -1, jei programos nurodytu vardu nera.
        int findFirstProgramBlock(const Word &programName);

        // uzkrauna visas eilutes is isorines atminties (txt failo) i vektoriu lines.
        // viskas pavyko - true, yra klaidu (pvz., yra per ilgu eiluciu) - false.
        bool load(const std::string &fileName, std::string &errorMsg);

        // grazina kiek yra is viso isorinej atminty bloku.
        int numberOfBlocks();

        // grazina failo, kuriame yra isorine atmintis, varda
        std::string getFileName();
    private:
        std::vector<std::string> lines;
        std::string fileName;
};

#endif // EXTERNAL_MEMORY_HPP