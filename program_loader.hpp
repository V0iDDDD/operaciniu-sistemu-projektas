#ifndef PROGRAM_LOADER_HPP
#define PROGRAM_LOADER_HPP

#include "memory.hpp"
#include <vector>

// Uzkrauna programos eilutes i supervizorine atminti. 
// Jei sintaksiskai teisinga programa, grazina true. 
// Priesingu atveju, grazina false (errorMsg tuomet paaiskina klaida).
bool parseProgram(Memory &mem, const std::vector<std::string> &programLines, std::string &errorMsg);

#endif // PROGRAM_LOADER_HPP