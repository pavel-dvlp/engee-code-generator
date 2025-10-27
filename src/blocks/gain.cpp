#include "block.hpp"

Gain::Gain(int id, const char* julia_k) 
    : Block(id, "Gain"), julia_k_(julia_k) 
{ 
    out_count_ = 1; 
}

void Gain::juliaComputeOutputExpression(std::ostream &os, int port) { 
    os << julia_k_ << " * ";
    this->inputs[0].print(os); 
}
