#include "channel_device.hpp"
#include "machine.hpp"

ChannelDevice::ChannelDevice(Memory &m) : mem(m) {}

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
        
        default:
            return false;
    }

    return true;
}