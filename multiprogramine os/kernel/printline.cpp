#include "system.hpp"

void PrintLine::run() {
    switch(step)
    {
        case 1:
        kernel->request(rOutputLine);
        break;
    }
}