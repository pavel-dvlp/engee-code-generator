#include "block.hpp"
#include <iostream>

JuliaFunction::JuliaFunction(int id, const char* type, std::string function) 
    : Block(id, type), function_(function) { out_count_ = 1; };

void JuliaFunction::juliaComputeOutputExpression(std::ostream &os, int port) {
    os << function_ << ".(";
    this->inputs[0].print(os);
    os << ")";
};