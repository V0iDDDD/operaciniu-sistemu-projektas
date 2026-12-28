#include "system.hpp"
#include <iostream>
#include <algorithm>

void PrintLine::run() {
    switch(step)
    {
        case 1:
            kernel->request(rOutputLine);
            break;
        
        case 2:
        {
            Element* e = getElement(rOutputLine);
            std::cout << "PrintLine: " << e->text << '\n';
            owned_resources.erase(std::remove(owned_resources.begin(), owned_resources.end(), e), owned_resources.end());
            delete e;
            step = 1;
            return;
        }
    }

    step++;
}