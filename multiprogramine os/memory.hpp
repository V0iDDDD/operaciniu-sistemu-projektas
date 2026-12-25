#ifndef MEMORY_HPP
#define MEMORY_HPP

#include <cstdint>
#include "machine.hpp"
 
class Memory {
public:
    Memory();

    Word readWord(int wordAddress);
    void writeWord(int wordAddress, const Word &word);

    Block readBlock(int blockNumber);
    void writeBlock(int blockNumber, const Block &block);
    void printBlock(int blockNumber);
    
private:
    uint8_t bytes[MEMORY_BYTES];
};

#endif // MEMORY_HPP