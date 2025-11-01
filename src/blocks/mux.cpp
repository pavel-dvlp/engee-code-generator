#include "block.hpp"
#include <iostream>
#include <cstdlib>

Mux::Mux(int id, int count) : Block(id, "Mux"), count_(count) { out_count_ = 1; } 
Demux::Demux(int id, int count) : Block(id, "Demux"), count_(count) { out_count_ = count; } 

void Mux::juliaComputeOutputExpression(std::ostream &os, int port) {
    InputPortInfo* signals[count_];
    for (auto& input: this->inputs) {
        int ind = std::stoi(input.type);
        signals[ind - 1] = &input;
    }

    os << "vcat(";
    for (int i = 0; i < count_; i++) {
        if (signals[i]) {
            signals[i]->print(os);
        } else {
            os << "0";
        }
        if (i < count_ - 1) {
            os << ", ";
        }
    }
    os << ")";
};

void Demux::juliaComputeOutputExpression(std::ostream &os, int port) {
    this->inputs[0].print(os);
    os << "[" << (port + 1) << "]";
};

int Demux::getOutputId(const char* portType) {
    return std::atoi(portType) - 1;
}
