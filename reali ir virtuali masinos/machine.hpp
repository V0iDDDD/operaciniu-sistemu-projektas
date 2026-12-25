#ifndef MACHINE_HPP
#define MACHINE_HPP

#include <string>
#include <array>

constexpr int WORD_SIZE = 4;    
constexpr int BLOCK_WORDS = 16;   
constexpr int USER_BLOCKS = 70;   
constexpr int SHARED_BLOCKS = 2;
constexpr int VIRTUAL_BLOCKS = 16;
constexpr int SUPER_BLOCKS = VIRTUAL_BLOCKS;

constexpr int TOTAL_BLOCKS = USER_BLOCKS + SUPER_BLOCKS;          
constexpr int TOTAL_WORDS  = TOTAL_BLOCKS * BLOCK_WORDS;          
constexpr int MEMORY_BYTES = TOTAL_WORDS * WORD_SIZE;             
 
constexpr int SHARED_FIRST_BLOCK = USER_BLOCKS - SHARED_BLOCKS;  
constexpr int SUPER_FIRST_BLOCK  = USER_BLOCKS;   

constexpr int SEMAPHORE_ADDRESS = (SHARED_FIRST_BLOCK + SHARED_BLOCKS) * BLOCK_WORDS - 1; // paskutinis bendrosios atminties zodis
constexpr int SHARED_DATA_WORDS = SHARED_BLOCKS * BLOCK_WORDS - 1; // 1 semaforui

using Word = std::string;   // 4 simboliai; skaicius - 4 hex simboliai ("FFF6" = -10)
using Block = std::array<Word, BLOCK_WORDS>;

#endif // MACHINE_HPP