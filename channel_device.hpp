#ifndef CHANNEL_DEVICE_HPP
#define CHANNEL_DEVICE_HPP
#include <cstdint>
#include "memory.hpp"
#include "external_memory.hpp"

constexpr uint8_t ST_DT_USER_MEMORY = 1;
constexpr uint8_t ST_DT_SUPERVISOR_MEMORY = 2;
constexpr uint8_t ST_DT_EXTERNAL_MEMORY = 3;
constexpr uint8_t ST_DT_IO_STREAM = 4;

class ChannelDevice {
    public:
        ChannelDevice(Memory &m, ExternalMemory &em);

        uint16_t SB = 0, DB = 0;
        uint8_t ST = 0, DT = 0;

        // vykdoma, kai procesas nori pasinaudoti kanalu irenginiu.
        // nukopijuoja bloka SB is irenginio ST i bloka DB irenginyje DT. 
        // true - klaidu nera.
        // false - ivyko klaida (pvz., nenustatytos ar klaidingai nustatytos registru reiksmes)
        bool xchg();

    private:
        Memory &mem;
        ExternalMemory &extmem;
};

#endif //CHANNEL_DEVICE_HPP