#include "block.hpp"
#include <iostream>
#include <cstring>
#include <string>

Integrator::Integrator(int id, std::string state0) 
    : StatefullBlock(id, "Integrator", state0) {
    out_count_ = 1;
}

Integrator2::Integrator2(int id, std::string state0) 
    : StatefullBlock(id, "Integrator2", state0) {
    out_count_ = 2;
}

void Integrator::juliaEvoluteStateExpression(std::ostream &os)
{
    this->printStateVar(os);
    if (this->inputs.size()) {
        os << " .+ t_step .* ";
        this->inputs[0].print(os);
    } 
}

void Integrator::juliaComputeOutputExpression(std::ostream &os, int port) {
    this->printStateVar(os); 
};

void Integrator2::juliaComputeOutputExpression(std::ostream &os, int port) {
    this->printStateVar(os); 
    os << "[" << (port + 1) << "]";
};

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
    os << " .+ t_step * vcat( ";
    this->printStateVar(os);
    os << "[1], ";
    this->inputs[0].print(os);
    os << ")";
}