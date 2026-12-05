#ifndef PROGRAM_LOADER_HPP
#define PROGRAM_LOADER_HPP

#include "memory.hpp"
#include "channel_device.hpp"
#include <vector>

// Uzkrauna programos eilutes i supervizorine atminti. 
// Jei sintaksiskai teisinga programa, grazina true. 
// Priesingu atveju, grazina false (errorMsg tuomet paaiskina klaida).
bool parseProgram(Memory &mem, const std::vector<std::string> &programLines, std::string &errorMsg);

// Uzkrauna validuotos programos komandas ir duomenis is supervizorines atminties i naudotojo atminti.
// Jei uztenka atminties, grazina true.
// Priesingu atveju, grazina false.
bool loadProgram(Memory &mem, ChannelDevice &chadev, std::array<bool, USER_BLOCKS - SHARED_BLOCKS> &usedBlocks, Word &ptr);

#endif // PROGRAM_LOADER_HPP