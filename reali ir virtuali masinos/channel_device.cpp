#include "channel_device.hpp"
#include "machine.hpp"
#include <iostream>

ChannelDevice::ChannelDevice(Memory &m, ExternalMemory &em) : mem(m), extmem(em){}

bool ChannelDevice::xchg() {
    Block block;

    switch (ST) {
        case ST_DT_USER_MEMORY:
            if (SB >= USER_BLOCKS) {
                return false;
            }

            block = mem.readBlock(SB);
            break;

        case ST_DT_SUPERVISOR_MEMORY:
            if (SB >= SUPER_BLOCKS) {
                return false;
            }

            block = mem.readBlock(SB + SUPER_FIRST_BLOCK);
            break;

        case ST_DT_EXTERNAL_MEMORY:
            if (SB >= extmem.numberOfBlocks()) {
                return false;
            }

            block = extmem.readBlock(SB);
            break;
        
        case ST_DT_IO_STREAM:
        {
            std::string line;
            if  (!std::getline(std::cin, line)) return false;

            if (line.length() > BLOCK_WORDS * WORD_SIZE) {
                line = line.substr(0, BLOCK_WORDS * WORD_SIZE);
            }

            while (line.length() < BLOCK_WORDS * WORD_SIZE) {
                line += '\0';
            }
            
            for (int i = 0; i < BLOCK_WORDS; ++i) {
                block.at(i) = line.substr(i * WORD_SIZE, WORD_SIZE);
            }

            break;
        }
            
        default:
            return false;
    }

    switch (DT) {
        case ST_DT_USER_MEMORY:
            if (DB >= USER_BLOCKS) {
                return false;
            }

            mem.writeBlock(DB, block);
            break;

        case ST_DT_SUPERVISOR_MEMORY:
            if (DB >= SUPER_BLOCKS) {
                return false;
            }

            mem.writeBlock(DB + SUPER_FIRST_BLOCK, block);
            break;
        
        case ST_DT_IO_STREAM:
            // DB ignoruojam
            for (int i = 0; i < BLOCK_WORDS; ++i) {
                for (int j = 0; j < WORD_SIZE; ++j) {
                    char c = block.at(i).at(j);
                    if (c != '\0') {
                        std::cout << c;
                    }
                }
            }
            break;

        default:
            return false;
    }

    return true;
}