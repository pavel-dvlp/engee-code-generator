#include "block.hpp"
#include <iostream>
#include <cstring>

Integrator2::Integrator2(int id) : Block(id, "Integrator2") {}
void Integrator2::check(void) {}

int Integrator2::getOutputId(const char* portType) {
    if (strcmp(portType, "x")) {
        return 0;
    } else if (strcmp(portType, "dx")) {
        return 1;
    } else {
        std::cout << "bad output port type for Integrator2" << std::endl;
        return 0;
    }
}


