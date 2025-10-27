#include "block.hpp"
#include <iostream>
#include <cstring>

Integrator2::Integrator2(int id, const char* state0) 
    : StatefullBlock(id, "Integrator2", state0) {
    out_count_ = 2;
}

int Integrator2::getOutputId(const char* portType) 
{
    if (strcmp(portType, "x")) {
        return 0;
    } else if (strcmp(portType, "dx")) {
        return 1;
    } else {
        std::cout << "bad output port type for Integrator2" << std::endl;
        return 0;
    }
}

void Integrator2::juliaEvoluteStateExpression(std::ostream &os)
{
    this->printStateVar(os);
    os << " + t_step * [ ";
    this->printStateVar(os);
    os << "[1], ";
    this->inputs[0].print(os);
    os << "]";
}